#include <Arduino.h>
#include <FreeRTOS.h>
#include <queue.h>

typedef struct {
    char source[20];
    float value;
    unsigned long timestamp;
} SensorData_t;

QueueHandle_t xSensorQueue;
unsigned long systemStartTime = 0;

void vTemperatureTask(void *pvParameters) {
    SensorData_t data;
    strcpy(data.source, "Temperature");
    data.value = 22.0;

    for (;;) {
        data.value += 0.4;
        data.timestamp = millis();
        xQueueSend(xSensorQueue, &data, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vLightSensorTask(void *pvParameters) {
    SensorData_t data;
    strcpy(data.source, "Light");
    data.value = 905;

    for (;;) {
        data.value += 10;
        data.timestamp = millis();
        xQueueSend(xSensorQueue, &data, 0);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void vReceiverTask(void *pvParameters) {
    SensorData_t rx;

    for (;;) {
        if (xQueueReceive(xSensorQueue, &rx, portMAX_DELAY) == pdPASS) {
            unsigned long elapsedTime = rx.timestamp - systemStartTime;
            unsigned long seconds = (elapsedTime / 1000) % 60;
            unsigned long minutes = (elapsedTime / 60000) % 60;
            unsigned long hours = (elapsedTime / 3600000) % 24;
            
            Serial.print("[");
            if (hours < 10) Serial.print("0");
            Serial.print(hours);
            Serial.print(":");
            if (minutes < 10) Serial.print("0");
            Serial.print(minutes);
            Serial.print(":");
            if (seconds < 10) Serial.print("0");
            Serial.print(seconds);
            Serial.print("] [RCVR] Received Data -> Source: ");
            Serial.print(rx.source);
            Serial.print(", Value: ");
            
            if (strcmp(rx.source, "Temperature") == 0) {
                Serial.print(rx.value, 1);
                Serial.println(" C");
            } else if (strcmp(rx.source, "Light") == 0) {
                Serial.print((int)rx.value);
                Serial.println(" Lux");
            } else {
                Serial.println(rx.value);
            }
        }
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    systemStartTime = millis();

    Serial.println("\nFreeRTOS(v10.4.3) - Scheduler Initializing...");
    
    xSensorQueue = xQueueCreate(10, sizeof(SensorData_t));

    if (xSensorQueue == NULL) {
        Serial.println("ERROR: Queue creation failed!");
        while (1);
    }
    Serial.println("INFO: Queue created successfully. (Size: 10 items)");

    xTaskCreate(
        vReceiverTask,
        "ReceiverTask",
        1000,
        NULL,
        2,
        NULL
    );
    Serial.println("INFO: Receiver Task created at HIGH priority.");

    xTaskCreate(
        vTemperatureTask,
        "TempTask",
        1000,
        NULL,
        1,
        NULL
    );

    xTaskCreate(
        vLightSensorTask,
        "LightTask",
        1000,
        NULL,
        1,
        NULL
    );
    Serial.println("INFO: Sensor Tasks created at LOW priority.");
    Serial.println("\nScheduler running...\n");

    vTaskStartScheduler();
}

void loop() {
    // Not used in FreeRTOS applications
}
