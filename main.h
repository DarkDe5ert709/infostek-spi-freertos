#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include "cmsis_os.h"
#include "spi_driver.h"
#include "crc16.h"
#include "freertos_tasks.h"

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/
// Размеры данных
#define DATA_SIZE      10240
#define BLOCK_SIZE     64
#define BLOCKS_COUNT   (DATA_SIZE / BLOCK_SIZE)  // 160

// Определение роли: MASTER или SLAVE
// Закомментируйте, если собираете для Slave
#define MASTER

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* Exported variables --------------------------------------------------------*/
extern SPI_HandleTypeDef hspi1;
extern DMA_HandleTypeDef hdma_spi1_rx;
extern DMA_HandleTypeDef hdma_spi1_tx;

// FreeRTOS объекты
extern SemaphoreHandle_t spi_mutex;
extern SemaphoreHandle_t dma_tx_complete;
extern SemaphoreHandle_t dma_rx_complete;
extern QueueHandle_t slave_request_queue;

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */