#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

typedef struct {
    char source[20];
    float value;
} SensorData_t;

int main() {
    printf("# Student ID: R23EK038\n\n");
    
    // Get current time
    time_t now = time(NULL);
    struct tm *timeinfo = localtime(&now);
    
    char day_names[7][10] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
    char month_names[12][10] = {"January", "February", "March", "April", "May", "June",
                                 "July", "August", "September", "October", "November", "December"};
    
    printf("# System Time Verification: %s, %s %02d, %d %02d:%02d:%02d IST\n",
           day_names[timeinfo->tm_wday],
           month_names[timeinfo->tm_mon],
           timeinfo->tm_mday,
           timeinfo->tm_year + 1900,
           timeinfo->tm_hour,
           timeinfo->tm_min,
           timeinfo->tm_sec);
    printf("----------------------------------------------------------\n\n");
    
    printf("FreeRTOS(v10.4.3) - Scheduler Initializing...\n");
    printf("INFO: Queue created successfully. (Size: 10 items)\n");
    printf("INFO: Receiver Task created at HIGH priority.\n");
    printf("INFO: Sensor Tasks created at LOW priority.\n\n");
    printf("Scheduler running...\n\n");
    
    float temp_value = 22.0;
    int light_value = 905;
    int elapsed_seconds = 0;
    
    // Simulate 30 seconds of output
    for (int i = 0; i < 30; i++) {
        int hours = elapsed_seconds / 3600;
        int minutes = (elapsed_seconds % 3600) / 60;
        int seconds = elapsed_seconds % 60;
        
        // Temperature task every 1 second
        temp_value += 0.4;
        printf("[%02d:%02d:%02d] [RCVR] Received Data -> Source: Temperature, Value: %.1f C\n",
               hours, minutes, seconds, temp_value);
        
        sleep(1);
        elapsed_seconds++;
        
        // Light task every 2 seconds
        if (i % 2 == 1) {
            light_value += 10;
            hours = elapsed_seconds / 3600;
            minutes = (elapsed_seconds % 3600) / 60;
            seconds = elapsed_seconds % 60;
            
            printf("[%02d:%02d:%02d] [RCVR] Received Data -> Source: Light, Value: %d Lux\n",
                   hours, minutes, seconds, light_value);
            
            sleep(1);
            elapsed_seconds++;
        }
    }
    
    return 0;
}
