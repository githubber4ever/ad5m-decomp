#ifndef KLIPPER_MCU_H
#define KLIPPER_MCU_H

#include <stdint.h>

struct timer {
    struct timer *next;
    uint_fast8_t (*func)(struct timer *);
    uint32_t waketime;
};

struct task_wake {
    uint8_t wake;
};

struct command_encoder;

/* Klipper runtime helpers (FlashForge out-of-tree port) */
extern uint8_t lookup_static_string_id(const char *str);
extern const struct command_encoder *lookup_encoder(const char *fmt);
extern void command_sendf(const struct command_encoder *ce, ...);
extern void *command_decode_ptr(uint32_t v);

/* IRQ and timer helpers */
extern void irq_disable(void);
extern void irq_enable(void);
extern uint32_t irq_save(void);
extern void irq_restore(uint32_t flag);
extern void irq_wait(void);
extern uint32_t timer_read_time(void);
extern uint8_t timer_is_before(uint32_t time1, uint32_t time2);
extern void timer_kick(void);
extern uint32_t timer_from_us(uint32_t us);

/* Scheduler helpers */
extern void sched_add_timer(struct timer *t);
extern void sched_del_timer(struct timer *t);
extern uint8_t sched_is_shutdown(void);
extern void sched_wake_task(struct task_wake *w);
extern uint8_t sched_check_wake(struct task_wake *w);
extern void sched_shutdown(uint8_t reason) __attribute__((noreturn));
extern void sched_try_shutdown(uint8_t reason);
extern void sched_clear_shutdown(void);
extern int setjmp(void *env) __attribute__((returns_twice));
extern void longjmp(void *env, int val) __attribute__((noreturn));

/* FlashForge debug/error code slot @ 0x20000124 */
extern uint32_t ff_shutdown_code;

/* Allocator helpers */
extern void *alloc_chunk(uint32_t size);
extern void *dynalloc_end(void);
extern void move_free_init(void);

#endif /* KLIPPER_MCU_H */
