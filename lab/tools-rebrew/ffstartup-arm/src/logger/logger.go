package logger

import (
	"fmt"
	"log"
	"os"
)

const (
	DEBUG = iota
	INFO
	WARN
	ERROR
)

const maxFileSize = 1024 * 1024

type Logger struct {
	console bool
	level   int
	file    *log.Logger
}

var fileLog Logger

func Config(fileName string, level int, console bool) error {
	fileLog.console = console
	fileLog.level = level
	if fileName != "" {
		RollFile(fileName)
		f, err := os.OpenFile(fileName, os.O_WRONLY|os.O_CREATE|os.O_APPEND, 0666)
		if err != nil {
			fmt.Printf("OpenFile(%s) error, %s\n", fileName, err.Error())
		} else {
			fileLog.file = log.New(f, "", log.LstdFlags)
		}
	}
	log.SetFlags(0)
	return nil
}

func RollFile(fileName string) {
	if !NeedRoll(fileName) {
		return
	}

	oldFileName := fileName + ".old"
	err := os.Remove(oldFileName)
	if err != nil {
		if !os.IsNotExist(err) {
			fmt.Printf("remove filename (%s) error, %s\n", oldFileName, err.Error())
		}
	} else {
		fmt.Printf("remove filename (%s) success\n", oldFileName)
	}
	err = os.Rename(fileName, oldFileName)
	if err != nil {
		fmt.Printf("rename filename(%s) to (%s) error, %s\n", fileName, oldFileName, err.Error())
	} else {
		fmt.Printf("rename filename(%s) to (%s) success\n", fileName, oldFileName)
	}
}

func NeedRoll(fileName string) bool {
	st, err := os.Stat(fileName)
	if err != nil && os.IsNotExist(err) {
		return false
	}

	if st.Size() >= maxFileSize {
		fmt.Printf("file size (%d), need roll\n", st.Size())
		return true
	}
	return false
}

func Debug(format string, args ...interface{}) {
	if fileLog.level <= DEBUG {
		if fileLog.file != nil {
			fileLog.file.SetPrefix("[DEBUG]")
			fileLog.file.Printf(format, args...)
		}
		if fileLog.console {
			log.SetPrefix("[DEBUG]")
			log.Printf(format, args...)
		}
	}
}

func Info(format string, args ...interface{}) {
	if fileLog.level <= INFO {
		if fileLog.file != nil {
			fileLog.file.SetPrefix("[INFO]")
			fileLog.file.Printf(format, args...)
		}
		if fileLog.console {
			log.SetPrefix("[INFO]")
			log.Printf(format, args...)
		}
	}
}

func Warn(format string, args ...interface{}) {
	if fileLog.level <= WARN {
		if fileLog.file != nil {
			fileLog.file.SetPrefix("[WARN]")
			fileLog.file.Printf(format, args...)
		}
		if fileLog.console {
			log.SetPrefix("[WARN]")
			log.Printf(format, args...)
		}
	}
}

func Error(format string, args ...interface{}) {
	if fileLog.level <= ERROR {
		if fileLog.file != nil {
			fileLog.file.SetPrefix("[ERROR]")
			fileLog.file.Printf(format, args...)
		}
		if fileLog.console {
			log.SetPrefix("[ERROR]")
			log.Printf(format, args...)
		}
	}
}
