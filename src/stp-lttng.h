
#if !defined(EMACS_STP_LTTNG_H) \
  || defined(LTTNG_UST_TRACEPOINT_HEADER_MULTI_READ)

# ifdef emacs
#  error the token "emacs" is a macro
# endif

# undef LTTNG_UST_TRACEPOINT_PROVIDER
# define LTTNG_UST_TRACEPOINT_PROVIDER emacs

# undef LTTNG_UST_TRACEPOINT_INCLUDE
# define LTTNG_UST_TRACEPOINT_INCLUDE "./stp-lttng.h"

# include <lttng/tracepoint.h>

LTTNG_UST_TRACEPOINT_EVENT (emacs, timer_start_idle,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, timer_stop_idle,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, timer_resume_idle,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, timer_check_enter,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (
  emacs, timer_check_return, LTTNG_UST_TP_ARGS (double, secs_arg),
  LTTNG_UST_TP_FIELDS (lttng_ust_field_float (double, secs_to_next,
					      secs_arg)))

LTTNG_UST_TRACEPOINT_EVENT (
  emacs, pre_command_hook,
  LTTNG_UST_TP_ARGS (size_t, len_arg, const char *, cmd_arg),
  LTTNG_UST_TP_FIELDS (lttng_ust_field_sequence_text (char, cmd,
						      cmd_arg, size_t,
						      len_arg)))

LTTNG_UST_TRACEPOINT_EVENT (
  emacs, post_command_hook,
  LTTNG_UST_TP_ARGS (size_t, len_arg, const char *, cmd_arg),
  LTTNG_UST_TP_FIELDS (lttng_ust_field_sequence_text (char, cmd,
						      cmd_arg, size_t,
						      len_arg)))

LTTNG_UST_TRACEPOINT_EVENT (emacs, read_key_sequence_enter,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, read_key_sequence_return,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, redisplay_enter,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, redisplay_return,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, garbage_collection_enter,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, gc_mark, LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, gc_sweep, LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

LTTNG_UST_TRACEPOINT_EVENT (emacs, garbage_collection_return,
			    LTTNG_UST_TP_ARGS (),
			    LTTNG_UST_TP_FIELDS ())

# ifndef EMACS_STP_LTTNG_H
#  define EMACS_STP_LTTNG_H

static inline void
stp_timer_start_idle (void)
{
  lttng_ust_tracepoint (emacs, timer_start_idle);
}

static inline void
stp_timer_stop_idle (void)
{
  lttng_ust_tracepoint (emacs, timer_stop_idle);
}

static inline void
stp_timer_resume_idle (void)
{
  lttng_ust_tracepoint (emacs, timer_resume_idle);
}

static inline void
stp_timer_check_enter (void)
{
  lttng_ust_tracepoint (emacs, timer_check_enter);
}

static inline bool
stp_timer_check_return_enabled_p (void)
{
  return lttng_ust_tracepoint_enabled (emacs, timer_check_return);
}

static inline void
stp_timer_check_return (double seconds)
{
  lttng_ust_tracepoint (emacs, timer_check_return, seconds);
}

static inline bool
stp_pre_command_hook_enabled_p (void)
{
  return lttng_ust_tracepoint_enabled (emacs, pre_command_hook);
}

static inline void
stp_pre_command_hook_2 (size_t len, const char cmd[len])
{
  lttng_ust_tracepoint (emacs, pre_command_hook, len, cmd);
}

static inline bool
stp_post_command_hook_enabled_p (void)
{
  return lttng_ust_tracepoint_enabled (emacs, post_command_hook);
}

static inline void
stp_post_command_hook_2 (size_t len, const char cmd[len])
{
  lttng_ust_tracepoint (emacs, post_command_hook, len, cmd);
}

static inline void
stp_read_key_sequence_enter (void)
{
  lttng_ust_tracepoint (emacs, read_key_sequence_enter);
}

static inline void
stp_read_key_sequence_return (void)
{
  lttng_ust_tracepoint (emacs, read_key_sequence_return);
}

static inline void
stp_redisplay_enter (void)
{
  lttng_ust_tracepoint (emacs, redisplay_enter);
}

static inline void
stp_redisplay_return (void)
{
  lttng_ust_tracepoint (emacs, redisplay_return);
}

static inline void
stp_garbage_collect_enter (void)
{
  lttng_ust_tracepoint (emacs, garbage_collection_enter);
}

static inline void
stp_gc_mark (void)
{
  lttng_ust_tracepoint (emacs, gc_mark);
}

static inline void
stp_gc_sweep (void)
{
  lttng_ust_tracepoint (emacs, gc_sweep);
}

static inline void
stp_garbage_collect_return (void)
{
  lttng_ust_tracepoint (emacs, garbage_collection_return);
}

# endif

#endif

#include <lttng/tracepoint-event.h>
