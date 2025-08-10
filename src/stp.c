

#include "stp.h"
#include "buffer.h"

#include <errno.h>

#ifdef HAVE_GETRUSAGE
# include <sys/resource.h>
#endif

static void
call_with_function_name (Lisp_Object fun,
			 void (*f) (size_t len, const char[len]))
{
  if (CONSP (fun) && SYMBOLP (XCAR (fun)))
    fun = XCAR (fun);

  if (SYMBOLP (fun))
    {
      Lisp_Object name = SYMBOL_NAME (fun);
      f (SBYTES (name), SSDATA (name));
    }
  else if (SUBRP (fun))
    {
      const char *name = XSUBR (fun)->symbol_name;
      f (strnlen (name, 64), name);
    }
  else
    f (3, "???");
}

void
stp_call_with_command_string (Lisp_Object cmd,
			      void (*f) (size_t len, const char[len]))
{
  call_with_function_name (cmd, f);
}

void
stp_call_with_key_sequence_string (size_t len, Lisp_Object keys[len],
				   void (*f) (size_t len,
					      const char[len]))
{
  Lisp_Object ea = make_event_array (len, keys);
  Lisp_Object s = Fprin1_to_string (ea, Qnil, Qnil);
  f (SBYTES (s), SSDATA (s));
}

void
stp_call_with_buffer_name (struct buffer *b,
			   void (*f) (size_t len, const char[len]))
{
  Lisp_Object name = BVAR (b, name);
  if (STRINGP (name))
    f (SBYTES (name), SSDATA (name));
  else if (NILP (name))
    f (3, "nil");
  else
    f (3, "???");
}

void
stp_call_with_timer_string (Lisp_Object timer,
			    void (*f) (size_t len, const char[len]))
{
  if (VECTORP (timer) && ASIZE (timer) == 10)
    {
      Lisp_Object fun = AREF (timer, 5);
      call_with_function_name (fun, f);
    }
  else
    f (3, "???");
}

size_t
stp_maxrss (void)
{
  size_t result;
#ifdef HAVE_GETRUSAGE
  struct rusage rusage;
  if (getrusage (RUSAGE_SELF, &rusage) != 0)
    error ("getrusage failed: %s", strerror (errno));
  result = rusage.ru_maxrss;
#else
  result = 0;
#endif
  return result;
}

void
syms_of_stp (void)
{
  stp_init_syms ();
}

void
init_stp (void)
{
}
