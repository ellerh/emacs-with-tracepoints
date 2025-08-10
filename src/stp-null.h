
#define X_(NAME, ...) \
  static inline void stp_##NAME STP_EXPAND_ARGS (__VA_ARGS__) {}
#define X(...) X_ (__VA_ARGS__, c99_dummy)

STP_EVENT_LIST (X)
#undef X
#undef X_

#define X_0(EVENT, _)
#define X_2(EVENT, T, A, _) \
  static inline bool stp_##EVENT##_enabled_p (void) { return false; }
#define X_4(EVENT, T1, A1, T2, A2, _) X_2 (EVENT, T1, A1, )
#define X_(EVENT, ...) \
  STP_APPEND_ARGCOUNT (X_, __VA_ARGS__) (EVENT, __VA_ARGS__)
#define X(...) X_ (__VA_ARGS__, c99_dummy)

STP_EVENT_LIST (X)
#undef X
#undef X_
#undef X_0
#undef X_2
#undef X_4

static inline void
stp_init_syms (void)
{
}
