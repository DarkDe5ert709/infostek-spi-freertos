#include "spi_driver.h"
#include "cmsis_os.h"

extern SemaphoreHandle_t dma_tx_complete;
extern SemaphoreHandle_t dma_rx_complete;

void SPI_TransmitReceive_DMA(uint8_t *tx_buf, uint8_t *rx_buf, uint16_t size) {
    HAL_SPI_TransmitReceive_DMA(&hspi1, tx_buf, rx_buf, size);
    // Ожидание завершения (в задаче)
    xSemaphoreTake(dma_tx_complete, portMAX_DELAY);
}