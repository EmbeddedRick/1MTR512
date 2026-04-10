#include <Arduino.h>

// ============= INCLUDE ORDER MATTERS! =============
// This order ensures no circular dependencies:
// 1. Common definitions first
// 2. Tasks (uses struct _data)
// 3. Task Manager 
// 4. Callbacks

#include "common.h"           // 1. Base definitions
#include "tasks.h"            // 3. Task functions
#include "task_manager.h"     // 4. Task control 


// ============= GLOBAL ROCKET DATA =============
struct rocket_data sumaq;

// ============= SETUP =============
void setup() {
    // Initialize serial communication
    serial_init(115200);
    delay(500);
    serial_println("\n\n=== ROCKET AVIONICS SYSTEM ===");
    serial_printf("Free heap before init: %d bytes\n", ESP.getFreeHeap());
    
    
    serial_printf("Free heap after rocket_init: %d bytes\n", ESP.getFreeHeap());
    
    // Create FreeRTOS tasks
    serial_println("Creating FreeRTOS tasks...");
    serial_printf("Free heap after tasks_init: %d bytes\n", ESP.getFreeHeap());
    serial_println("Setup complete!\n");
 
}

// ============= MAIN LOOP =============
void loop() {
    // Print heap status periodically
    static unsigned long lastHeapCheck = 0;
    if(millis() - lastHeapCheck > 5000) {
        serial_printf("Heap: %d bytes | Tasks running: %d\n", 
                      ESP.getFreeHeap(), 
                      uxTaskGetNumberOfTasks());
        lastHeapCheck = millis();
    }
    
    // Yield to FreeRTOS scheduler
    vTaskDelay(pdMS_TO_TICKS(100));
}
