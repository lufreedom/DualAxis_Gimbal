#ifndef __GD25Q64ESIG_H
#define __GD25Q64ESIG_H

#include "spi.h"

// GD25Q64 容量 8MB
#define GD25Q64_SIZE        (8 * 1024 * 1024UL)
#define GD25_PAGE_SIZE      256U
#define GD25_SECTOR_SIZE    4096U
#define GD25_BLOCK_SIZE     65536U

// 指令集
#define GD25_WRITE_EN       0x06U
#define GD25_WRITE_DIS      0x04U
#define GD25_RD_STATUS      0x05U
#define GD25_WR_STATUS      0x01U
#define GD25_READ_DATA      0x03U
#define GD25_FAST_READ      0x0BU
#define GD25_PAGE_PROG      0x02U
#define GD25_SECTOR_ERASE   0x20U
#define GD25_BLOCK_ERASE64  0xD8U
#define GD25_CHIP_ERASE     0xC7U
#define GD25_READ_ID        0x90U

// 底层单字节手收发
uint8_t FLASH_SPI_RWByte(uint8_t txdat);
// 等待Flash空闲
void FLASH_WaitBusy(void);
// 读取ID
uint32_t FLASH_ReadID(void);
// 整片擦除
void FLASH_ChipErase(void);
// 4K扇区擦除
void FLASH_SectorErase(uint32_t addr);
//页写入(256字节)
void FLASH_PageWrite(uint32_t addr, uint8_t *pbuf, uint16_t len);
// 任意地址多字节写入(自动分页)
void FLASH_BufWrite(uint32_t addr, uint8_t *pbuf, uint32_t len);
// 任意地址多字节读取
void FLASH_BufRead(uint32_t addr, uint8_t *pbuf, uint32_t len);



#endif


