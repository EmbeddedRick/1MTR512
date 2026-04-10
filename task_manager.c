#include "task_manager.h"

// ============= BASIC TASK CONTROL =============

void task_manager_suspend_all(void) {
    if(telemetryTask) vTaskSuspend(telemetryTask);
    if(motorControlTask) vTaskSuspend(motorControlTask);
}

void task_manager_resume_telemetry(void) {
    if(telemetryTask) vTaskResume(telemetryTask);
}

void task_manager_resume_motor_control(void) {
    if(motorControlTask) vTaskResume(motorControlTask);
}


// ============= STATE-BASED TASK PRESETS =============

void task_manager_set_state_off(void) {
    serial_println("Task Manager: Setting OFF state");
    task_manager_suspend_all();
}

void task_manager_set_state_config(void) {
    serial_println("Task Manager: Setting CONFIG state");
    task_manager_suspend_all();
    task_manager_resume_telemetry();
    task_manager_resume_data_logging();
}