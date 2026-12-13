#include "klipper_mcu.h"

struct move_node {
    struct move_node *next;
};

struct move_queue_head {
    struct move_node *first;
    struct move_node *last;
};

struct oid_s {
    void *type;
    void *data;
};

extern uint16_t move_count;
extern uint8_t move_item_size;
extern uint8_t oid_count;
extern struct oid_s *oids;
extern uint32_t config_crc;
extern void move_queue_setup_shutdown(void) __attribute__((noreturn));

void move_queue_clear(struct move_queue_head *mh) {
    mh->first = (struct move_node *)0;
}

void move_queue_setup(struct move_queue_head *mh, int size) {
    mh->first = (struct move_node *)0;
    mh->last = (struct move_node *)0;
    if (size > 255 || move_count)
        move_queue_setup_shutdown();
    if (size > move_item_size)
        move_item_size = size;
}

void *oid_lookup(uint8_t oid, void *type) {
    if (oid >= oid_count || type != oids[oid].type) {
        ff_shutdown_code = 45;
        sched_shutdown(lookup_static_string_id("Invalid oid type"));
    }
    return oids[oid].data;
}

void command_allocate_oids(uint32_t *args) {
    if (oids) {
        ff_shutdown_code = 47;
        sched_shutdown(lookup_static_string_id("oids already allocated"));
    }
    uint8_t count = args[0];
    oids = alloc_chunk(sizeof(oids[0]) * count);
    oid_count = count;
}

void command_get_config(uint32_t *args) {
    (void)args;
    command_sendf(lookup_encoder("config is_config=%c crc=%u is_shutdown=%c move_count=%hu"),
                  move_count != 0, config_crc, sched_is_shutdown(), move_count);
}

void command_get_clock(uint32_t *args) {
    (void)args;
    command_sendf(lookup_encoder("clock clock=%u"), timer_read_time());
}

void command_emergency_stop(uint32_t *args) {
    (void)args;
    ff_shutdown_code = 49;
    sched_shutdown(lookup_static_string_id("Command request"));
}

void command_clear_shutdown(uint32_t *args) {
    (void)args;
    sched_clear_shutdown();
}
