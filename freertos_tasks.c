#include "freertos_tasks.h"
#include "spi_driver.h"
#include "crc16.h"
#include "cmsis_os.h"

extern SemaphoreHandle_t spi_mutex;
extern QueueHandle_t slave_request_queue;

uint8_t master_tx_data[DATA_SIZE];
uint8_t master_rx_data[DATA_SIZE];

void MasterSendTask(void *argument) {
    TickType_t last_wake_time = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(200); // 5 Гц

    // Инициализация данных (например, заполнить паттерном)
    for (uint32_t i = 0; i < DATA_SIZE; i++) master_tx_data[i] = i % 256;

    for (;;) {
        vTaskDelayUntil(&last_wake_time, period);
        uint16_t crc = crc16(master_tx_data, DATA_SIZE - 2);
        master_tx_data[DATA_SIZE-2] = crc >> 8;
        master_tx_data[DATA_SIZE-1] = crc & 0xFF;

        for (uint32_t i = 0; i < BLOCKS_COUNT; i++) {
            if (xSemaphoreTake(spi_mutex, portMAX_DELAY) == pdTRUE) {
                uint8_t tx_block[BLOCK_SIZE];
                memcpy(tx_block, &master_tx_data[i * BLOCK_SIZE], BLOCK_SIZE);
                SPI_TransmitReceive_DMA(tx_block, &master_rx_data[i * BLOCK_SIZE], BLOCK_SIZE);
                xSemaphoreGive(spi_mutex);
            }
        }
    }
}

void MasterReceiveTask(void *argument) {
    uint8_t dummy;
    for (;;) {
        if (xQueueReceive(slave_request_queue, &dummy, portMAX_DELAY) == pdTRUE) {
            // Принимаем блоки от Slave
            for (uint32_t i = 0; i < BLOCKS_COUNT; i++) {
                if (xSemaphoreTake(spi_mutex, portMAX_DELAY) == pdTRUE) {
                    uint8_t rx_block[BLOCK_SIZE];
                    uint8_t tx_dummy[BLOCK_SIZE] = {0};
                    SPI_TransmitReceive_DMA(tx_dummy, rx_block, BLOCK_SIZE);
                    memcpy(&master_rx_data[i * BLOCK_SIZE], rx_block, BLOCK_SIZE);
                    xSemaphoreGive(spi_mutex);
                }
            }
            // Проверка CRC
            uint16_t received_crc = (master_rx_data[DATA_SIZE-2] << 8) | master_rx_data[DATA_SIZE-1];
            uint16_t calc_crc = crc16(master_rx_data, DATA_SIZE - 2);
            if (received_crc == calc_crc) {
                // Успех
            }
        }
    }
}