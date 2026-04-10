#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#ifdef __cplusplus
extern "C" {
#endif

// NO INCLUDES - avoid circular dependency!
// task_manager.h does NOT need to know about tasks.h internals
// The task handles are just opaque FreeRTOS types

// Task control functions
void task_manager_suspend_all(void);
void task_manager_resume_telemetry(void);
void task_manager_resume_motor_control(void);
void task_manager_resume_recovery(void);
void task_manager_resume_data_logging(void);

// State-specific presets
void task_manager_set_state_off(void);
void task_manager_set_state_config(void);
void task_manager_set_state_ready(void);
void task_manager_set_state_prelaunch(void);
void task_manager_set_state_motor_burn(void);
void task_manager_set_state_apogee(void);
void task_manager_set_state_recovery(void);

#ifdef __cplusplus
}
#endif

#endif // TASK_MANAGER_H
