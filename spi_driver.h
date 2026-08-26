#ifndef SPI_DRIVER_H
#define SPI_DRIVER_H
#include "main.h"

#define DATA_SIZE   10240
#define BLOCK_SIZE  64
#define BLOCKS_COUNT (DATA_SIZE / BLOCK_SIZE)

extern SPI_HandleTypeDef hspi1;

void SPI_TransmitReceive_DMA(uint8_t *tx_buf, uint8_t *rx_buf, uint16_t size);
#endif