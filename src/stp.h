
#ifndef EMACS_STP_H
#define EMACS_STP_H

#include "config.h"

#include "lisp.h"

static inline void stp_timer_start_idle (void);
static inline void stp_timer_stop_idle (void);
static inline void stp_timer_resume_idle (void);
static inline void stp_timer_check_begin (void);
static inline bool stp_timer_check_end_enabled_p (void);
static inline void stp_timer_check_end (double secs_to_next);
static inline void stp_pre_command_hook_2 (void);
static inline void stp_post_command_hook_2 (void);
static inline void stp_read_key_sequence_begin (void);
static inline void stp_read_key_sequence_end_2 (size_t len,
						Lisp_Object[len]);
static inline void stp_redisplay_begin (void);
static inline void stp_redisplay_end (void);
static inline void stp_gc_begin (void);
static inline void stp_gc_mark (void);
static inline void stp_gc_sweep (void);
static inline void stp_gc_end (void);
static inline void stp_set_buffer_internal_2 (struct buffer *b);
static inline void stp_timer_event_handler_2 (Lisp_Object timer);
static inline void stp_begin_evt (void);
static inline void stp_end_evt (void);

#define STP_EVENT_LIST(A)                    \
  A (timer_start_idle)                       \
  A (timer_stop_idle)                        \
  A (timer_resume_idle)                      \
  A (timer_check_begin)                      \
  A (timer_check_end, double, secs_to_next)  \
  A (pre_command_hook, string, cmd)          \
  A (post_command_hook, string, cmd)         \
  A (read_key_sequence_begin)                \
  A (read_key_sequence_end, string, keys)    \
  A (redisplay_begin)                        \
  A (redisplay_end)                          \
  A (gc_begin)                               \
  A (gc_mark)                                \
  A (gc_sweep)                               \
  A (gc_end)                                 \
  A (set_buffer_internal, string, buffer)    \
  A (timer_event_handler, string, timer_fun) \
  A (begin_evt)                              \
  A (end_evt)

/* Trick to "count" the number of arguments.  Note: that
   STP_COUNT_COMMAS() and STP_COUNT_COMMAS(x) both expand to 0;
   STP_COUNT_COMMAS(,) expands to 1. */
#define STP_COUNT_COMMAS_(_, _0, _1, _2, _3, _4, _5, _6, N, ...) N
#define STP_COUNT_COMMAS(...) \
  STP_COUNT_COMMAS_ (_, __VA_ARGS__, 6, 5, 4, 3, 2, 1, 0, _)

#define STP_CONCAT_TOKENS_(token1, token2) token1##token2
#define STP_CONCAT_TOKENS(token1, token2) \
  STP_CONCAT_TOKENS_ (token1, token2)

#define STP_APPEND_ARGCOUNT(token, ...) \
  STP_CONCAT_TOKENS (token, STP_COUNT_COMMAS (__VA_ARGS__))

#define STP_ARG_string(name) \
  size_t name##_len, const char name[name##_len]
#define STP_ARG_double(name) double name
#define STP_ARG_size_t(name) size_t name

#define STP_EXPAND_ARGS_0(_) void
#define STP_EXPAND_ARGS_2(type, name, _) STP_ARG_##type (name)
#define STP_EXPAND_ARGS_4(type1, name1, type2, name2, _) \
  STP_EXPAND_ARGS_2 (type1, name1, )                     \
  , STP_EXPAND_ARGS_2 (type2, name2, )
#define STP_EXPAND_ARGS(...) \
  (STP_APPEND_ARGCOUNT (STP_EXPAND_ARGS_, __VA_ARGS__) (__VA_ARGS__))

#ifndef HAVE_TRACEPOINTS
# include "stp-null.h"
#else
# ifdef HAVE_LTTNG
/* Workaround for -Demacs in Makefile */
#  undef emacs
#  include "stp-lttng.h"
#  define emacs
# elif defined HAVE_STP_PRINTF
#  include "stp-printf.h"
# else
#  error tracepoints not implemented
# endif
#endif

extern void stp_call_with_command_string (
  Lisp_Object cmd, void (*f) (size_t len, const char[len]));

extern void stp_call_with_key_sequence_string (
  size_t len, Lisp_Object keys[len],
  void (*f) (size_t len, const char[len]));

extern void stp_call_with_buffer_name (struct buffer *,
				       void (*f) (size_t len,
						  const char[len]));

extern void stp_call_with_timer_string (Lisp_Object timer,
					void (*f) (size_t len,
						   const char[len]));

extern size_t stp_maxrss (void);

extern void syms_of_stp (void);
extern void init_stp (void);

static inline void
stp_pre_command_hook_2 (void)
{
  if (stp_pre_command_hook_enabled_p ())
    stp_call_with_command_string (Vthis_command,
				  stp_pre_command_hook);
}

static inline void
stp_post_command_hook_2 (void)
{
  if (stp_post_command_hook_enabled_p ())
    stp_call_with_command_string (Vthis_command,
				  stp_post_command_hook);
}

static inline void
stp_read_key_sequence_end_2 (size_t len, Lisp_Object keys[len])
{
  if (stp_read_key_sequence_end_enabled_p ())
    stp_call_with_key_sequence_string (len, keys,
				       stp_read_key_sequence_end);
}

static inline void
stp_set_buffer_internal_2 (struct buffer *b)
{
  if (stp_set_buffer_internal_enabled_p ())
    stp_call_with_buffer_name (b, stp_set_buffer_internal);
}

static inline void
stp_timer_event_handler_2 (Lisp_Object timer)
{
  if (stp_timer_event_handler_enabled_p ())
    stp_call_with_timer_string (timer, stp_timer_event_handler);
}

#endif
