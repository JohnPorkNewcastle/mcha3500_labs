#ifndef DATA_LOGGING_H
#define DATA_LOGGING_H

#ifdef __cplusplus
extern "C" {
#endif

void logging_init(void);
void logging_stop(void);       // renamed from pend_logging_stop()
void pend_logging_start(void); // updates the function pointer & starts timer

#ifdef __cplusplus
}
#endif

#endif
