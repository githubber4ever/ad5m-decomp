#!/usr/bin/env python3
"""Apply the explicitly authorized 20-byte stock kernel metadata patch."""
import argparse
import hashlib
import json
import os
import stat
from pathlib import Path

IMAGE_BYTES = 12970156
ID_OFFSET = 0xACC154
STOCK_ID = bytes.fromhex('07002ca89d308edcf17b1bdca56d38bc46972263')
STOCK_SHA256 = '902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6'
NOTE_HEADER = bytes.fromhex('040000001400000003000000474e5500')


def patch(image):
    image = bytes(image)
    if len(image) != IMAGE_BYTES:
        raise ValueError('wrong stock kernel image size')
    if image[ID_OFFSET - 16:ID_OFFSET] != NOTE_HEADER:
        raise ValueError('expected GNU build-ID note is missing')
    result = image[:ID_OFFSET] + STOCK_ID + image[ID_OFFSET + 20:]
    if hashlib.sha256(result).hexdigest() != STOCK_SHA256:
        raise ValueError('kernel differs from stock outside the permitted build-ID field')
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('input', type=Path, help='source-built raw Image; left unchanged')
    parser.add_argument('output', type=Path, help='new file for the patched Image')
    args = parser.parse_args()
    created = False
    original = None
    output_ref = None
    try:
        # resolve() follows symlinks, so a symlinked output aliasing the
        # input is rejected here; a hardlink alias (distinct paths, same
        # inode) is caught by the stat check after reading the input.
        if args.input.resolve() == args.output.resolve():
            raise ValueError('input and output must be different files')
        # Reject non-regular input before reading: a FIFO/device would
        # block forever in read_bytes() and never reach validation.
        # O_NONBLOCK+fstat on the open fd (not a path stat) also closes
        # the stat->read swap race: a FIFO swapped in after a path stat
        # cannot block the read, and input_stat names the inode read.
        input_fd = os.open(args.input, os.O_RDONLY | os.O_NONBLOCK)
        try:
            input_stat = os.fstat(input_fd)
            if not stat.S_ISREG(input_stat.st_mode):
                raise ValueError('input must be a regular file')
            # Reject wrong-size regular files from the inode stat before
            # reading: patch() would reject them anyway, but only after
            # loading the whole file into memory.
            if input_stat.st_size != IMAGE_BYTES:
                raise ValueError('wrong stock kernel image size')
            with os.fdopen(input_fd, 'rb') as input_file:
                input_fd = -1
                original = input_file.read(IMAGE_BYTES + 1)
            if len(original) != IMAGE_BYTES:
                raise ValueError('wrong stock kernel image size')
        finally:
            if input_fd >= 0:
                os.close(input_fd)
        output_ref = args.output
        # Reject a symlinked output explicitly: open('xb') follows a
        # symlink target's existence check only via failure, but a
        # dangling symlink or a symlink to a non-existent path would
        # create the target instead of failing cleanly. Hardlink
        # aliasing (same inode, distinct paths) is stat-checked below.
        if output_ref.is_symlink():
            raise ValueError('output must not be a symlink')
        if input_stat is not None and output_ref.is_file():
            try:
                output_stat = output_ref.stat()
            except OSError:
                output_stat = None
            if output_stat is not None and (output_stat.st_dev, output_stat.st_ino) == \
                    (input_stat.st_dev, input_stat.st_ino):
                raise ValueError('input and output must be different files')
        result = patch(original)
        # O_EXCL|O_NOFOLLOW closes the check-then-open symlink race:
        # a symlink swapped in after is_symlink() fails here instead
        # of writing through to its target.
        output_fd = os.open(args.output, os.O_WRONLY | os.O_CREAT | os.O_EXCL |
                            getattr(os, 'O_NOFOLLOW', 0))
        created = True
        try:
            with os.fdopen(output_fd, 'wb') as output:
                output_fd = -1
                output.write(result)
                output.flush()
                os.fsync(output.fileno())
        except OSError:
            # Partial write: remove the file this run created so no
            # truncated Image survives a failed patch. Keep created
            # set until the unlink succeeds so the outer handler
            # retries it if this attempt fails.
            if output_fd >= 0:
                os.close(output_fd)
            try:
                args.output.unlink()
                created = False
            except OSError:
                pass
            raise
    except (OSError, ValueError) as error:
        # Never leave a partial output behind a failed patch, and never
        # delete a pre-existing file this run did not create.
        if created:
            try:
                args.output.unlink()
            except OSError:
                pass
        parser.exit(1, f'{error}\n')
    if original is None:
        parser.exit(1, 'internal error: no input read\n')
    print(json.dumps({'operation': 'explicit GNU build-ID metadata patch',
                      'input_sha256': hashlib.sha256(original).hexdigest(),
                      'old_build_id': original[ID_OFFSET:ID_OFFSET + 20].hex(),
                      'new_build_id': STOCK_ID.hex(),
                      'different_bytes': sum(a != b for a, b in zip(original, result)),
                      'output_sha256': STOCK_SHA256,
                      'output_bytes': len(result)}, indent=2))


if __name__ == '__main__':
    main()
