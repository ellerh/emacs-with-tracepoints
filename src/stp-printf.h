
#ifndef EMACS_STP_PRINTF_H
#define EMACS_STP_PRINTF_H

struct stp_event_set
{
#define X_(NAME, ...) size_t NAME : 1;
#define X(...) X_ (__VA_ARGS__, c99_dummy)
  STP_EVENT_LIST (X)
#undef X
#undef X_
};

extern struct stp_event_set stp_enabled_events;

#define STP_EXPAND_VAL_string(name) (int) name##_len, name
#define STP_EXPAND_VAL_double(name) name
#define STP_EXPAND_VAL_size_t(name) name

#define STP_EXPAND_VALS_0(_)
#define STP_EXPAND_VALS_2(type, name, _) STP_EXPAND_VAL_##type (name)
#define STP_EXPAND_VALS_4(type1, name1, type2, name2) \
  STP_EXPAND_VALS_2 (type1, name1), STP_EXPAND_VALS_2 (type2, name2)
#define STP_EXPAND_VALS(...) \
  STP_APPEND_ARGCOUNT (STP_EXPAND_VALS_, __VA_ARGS__) (__VA_ARGS__)

#define X_(EVENT, ...)                                         \
  extern void stp_print_##EVENT STP_EXPAND_ARGS (__VA_ARGS__); \
  static inline void stp_##EVENT STP_EXPAND_ARGS (__VA_ARGS__) \
  {                                                            \
    if (stp_enabled_events.EVENT)                              \
      stp_print_##EVENT (STP_EXPAND_VALS (__VA_ARGS__));       \
  }
#define X(...) X_ (__VA_ARGS__, c99_dummy)

STP_EVENT_LIST (X)
#undef X
#undef X_

#define X_0(EVENT, _)
#define X_2(EVENT, T, A, _)                         \
  static inline bool stp_##EVENT##_enabled_p (void) \
  {                                                 \
    return stp_enabled_events.EVENT;                \
  }
#define X_4(EVENT, T1, A1, T2, A2, _) X_2 (EVENT, T1, A1, _)
#define X_(EVENT, ...) \
  STP_APPEND_ARGCOUNT (X_, __VA_ARGS__) (EVENT, __VA_ARGS__)
#define X(...) X_ (__VA_ARGS__, c99_dummy)

STP_EVENT_LIST (X)
#undef X
#undef X_
#undef X_0
#undef X_2
#undef X_4

extern void stp_printf_init_syms (void);

static inline void
stp_init_syms (void)
{
  stp_printf_init_syms ();
}

#endif
