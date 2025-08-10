
#include "config.h"

#include <errno.h>
#include <timespec.h>
#include "stp.h"

struct stp_event_set stp_enabled_events = {};

static FILE *traceout;

static void
print_timestamp (void)
{
  struct timespec ts = current_timespec ();
  char buf[32];
  strftime (buf, sizeof buf, "%F %T", localtime (&ts.tv_sec));
  fprintf (traceout, "[%s.%09ld]", buf, ts.tv_nsec);
}

#define PRINT_ARG_string(name) \
  fwrite (name, sizeof name[0], name##_len, traceout);
#define PRINT_ARG_double(name) fprintf (traceout, "%f", name);
/* #define PRINT_ARG_size_t(name) fprintf (traceout, "%zu", name); */

#define PRINT_ARGS_0(_)
#define PRINT_ARGS_2(type, name, _)  \
  fputs (" " #name " = ", traceout); \
  PRINT_ARG_##type (name)
#define PRINT_ARGS(...) \
  STP_APPEND_ARGCOUNT (PRINT_ARGS_, __VA_ARGS__) (__VA_ARGS__)

#define X_(EVENT, ...)                                 \
  void stp_print_##EVENT STP_EXPAND_ARGS (__VA_ARGS__) \
  {                                                    \
    print_timestamp ();                                \
    fputs (" " #EVENT, traceout);                      \
    PRINT_ARGS (__VA_ARGS__)                           \
    fputs ("\n", traceout);                            \
  }
#define X(...) X_ (__VA_ARGS__, c99_dummy)

STP_EVENT_LIST (X)
#undef X
#undef X_

static void
set_traceout (Lisp_Object file)
{
  if (traceout != NULL)
    error ("traceout already set");

  FILE *newout;
  if (NILP (file))
    newout = stderr;
  else
    {
      CHECK_STRING (file);
      const char *name = SSDATA (file);
      FILE *stream = fopen (name, "w");
      if (stream == NULL)
	error ("fopen failed: %s", strerror (errno));
      newout = stream;
    }

  if (traceout != NULL)
    {
      fflush (traceout);
      if (traceout != stderr)
	fclose (traceout);
    }
  traceout = newout;
}

static void
enable_event (size_t len, const char name[len])
{
  if (false)
    ;
#define X_(NAME, ...)                       \
  else if (strncmp (name, #NAME, len) == 0) \
  {                                         \
    stp_enabled_events.NAME = true;         \
  }
#define X(...) X_ (__VA_ARGS__, c99_dummy)
  STP_EVENT_LIST (X)
#undef X
#undef X_
  else error ("Unknown event type: %*s", (int) len, name);
}

DEFUN ("stp-begin", Fstp_begin, Sstp_begin, 2, 2, NULL,
       doc: /* Begin tracing of EVENTS writing them to FILE.
If EVENTS is a list of strings, then enable tracing of the selected events.
If EVENTS is nil, then trace no events.
If EVENTS is t, trace all events.
If FILE is a string, write to the file with name FILE.
If FILE is nil, write to stderr. */)
(Lisp_Object events, Lisp_Object file)
{
  set_traceout (file);

  if (EQ (events, Qt))
    memset (&stp_enabled_events, ~0, sizeof stp_enabled_events);
  else
    {
      memset (&stp_enabled_events, 0, sizeof stp_enabled_events);
      stp_enabled_events.begin_evt = true;
      stp_enabled_events.end_evt = true;
      for (; CHECK_LIST (events), CONSP (events);
	   events = XCDR (events))
	{
	  Lisp_Object event = XCAR (events);
	  CHECK_STRING (event);
	  const char *s = SSDATA (event);
	  size_t len = SBYTES (event);
	  enable_event (len, s);
	};
    }

  stp_begin_evt ();
  return Qnil;
}

DEFUN ("stp-end", Fstp_end, Sstp_end, 0, 0, NULL,
       doc: /* Set the file to which to write traced events.
If FILE is a string, write to the file with name FILE.
If FILE is nil, write to stderr. */)
(void)
{
  stp_end_evt ();
  if (traceout == NULL)
    error ("traceout not set");
  fflush (traceout);
  if (traceout != stderr)
    fclose (traceout);
  traceout = NULL;
  return Qnil;
}

void
stp_printf_init_syms (void)
{
  defsubr (&Sstp_begin);
  defsubr (&Sstp_end);
}
