#ifndef _MDM_MDR_H_
#define _MDM_MDR_H_

int mdm_mdr_exception_register(void);
int mdm_mdr_exception_unregister(void);
int mdm_mdr_trigger_exception(void);
bool mdm_mdr_is_switch_on(void);
int set_mdr_crash_reason(char *failure_calltrace);

extern int get_subsystem_calltrace(char *subsystem_calltrace);

#endif
