#include "gd25q64esig.h"
/**
 * @brief SPI单字节收发
 */
uint8_t FLASH_SPI_RWByte(uint8_t txdat)
{
    uint8_t rxdat = 0;
    HAL_SPI_TransmitReceive(&hspi1, &txdat, &rxdat, 1, 1000);
    return rxdat;
}

/**
 * @brief 查询BUSY位，等待操作完成
 */
void FLASH_WaitBusy(void)
{
    uint8_t sta = 0;
    FLASH_CS_LOW();
    FLASH_SPI_RWByte(GD25_RD_STATUS);
    do
    {
        sta = FLASH_SPI_RWByte(0xFF);
    } while ((sta & 0x01U) != 0U);
    FLASH_CS_HIGH();
}

/**
 * @brief 读取厂商+设备ID
 */
uint32_t FLASH_ReadID(void)
{
    uint32_t id = 0;
    FLASH_CS_LOW();
    FLASH_SPI_RWByte(GD25_READ_ID);
    FLASH_SPI_RWByte(0x00);
    FLASH_SPI_RWByte(0x00);
    id |= (uint32_t)FLASH_SPI_RWByte(0xFF) << 16;
    id |= (uint32_t)FLASH_SPI_RWByte(0xFF) << 8;
    id |= FLASH_SPI_RWByte(0xFF);
    FLASH_CS_HIGH();
    return id;
}

/**
 * @brief 整片擦除
 */
void FLASH_ChipErase(void)
{
    FLASH_CS_LOW();
    FLASH_SPI_RWByte(GD25_WRITE_EN);
    FLASH_CS_HIGH();

    FLASH_CS_LOW();
    FLASH_SPI_RWByte(GD25_CHIP_ERASE);
    FLASH_CS_HIGH();

    FLASH_WaitBusy();
}

/**
 * @brief 4K扇区擦除  addr:扇区起始地址
 */
void FLASH_SectorErase(uint32_t addr)
{
    FLASH_CS_LOW();
    FLASH_SPI_RWByte(GD25_WRITE_EN);
    FLASH_CS_HIGH();

    FLASH_CS_LOW();
    FLASH_SPI_RWByte(GD25_SECTOR_ERASE);
    FLASH_SPI_RWByte((addr >> 16) & 0xFFU);
    FLASH_SPI_RWByte((addr >> 8) & 0xFFU);
    FLASH_SPI_RWByte(addr & 0xFFU);
    FLASH_CS_HIGH();

    FLASH_WaitBusy();
}

/**
 * @brief 单页写入 最大256字节
 */
void FLASH_PageWrite(uint32_t addr, uint8_t *pbuf, uint16_t len)
{
    uint16_t i;
    FLASH_CS_LOW();
    FLASH_SPI_RWByte(GD25_WRITE_EN);
    FLASH_CS_HIGH();

    FLASH_CS_LOW();
    FLASH_SPI_RWByte(GD25_PAGE_PROG);
    FLASH_SPI_RWByte((addr >> 16) & 0xFFU);
    FLASH_SPI_RWByte((addr >> 8) & 0xFFU);
    FLASH_SPI_RWByte(addr & 0xFFU);

    for(i = 0; i < len; i++)
    {
        FLASH_SPI_RWByte(pbuf[i]);
    }
    FLASH_CS_HIGH();
    FLASH_WaitBusy();
}

/**
 * @brief 任意长度写入，自动分页处理
 * @param addr 起始地址 0~8MB-1
 * @param pbuf 数据源地址
 * @param len  数据长度
 */
void FLASH_BufWrite(uint32_t addr, uint8_t *pbuf, uint32_t len)
{
    uint32_t page_off = addr % GD25_PAGE_SIZE;
    uint32_t page_remain = GD25_PAGE_SIZE - page_off;
    uint32_t wr_len;

    while(len > 0U)
    {
        wr_len = (len > page_remain) ? page_remain : len;
        FLASH_PageWrite(addr, pbuf, wr_len);
        addr += wr_len;
        pbuf += wr_len;
        len -= wr_len;
        page_remain = GD25_PAGE_SIZE;
    }
}

/**
 * @brief 任意地址任意长度读取
 * @param addr 起始地址 0~8MB-1
 * @param pbuf 接收缓冲区
 * @param len 读取字节数
 */
void FLASH_BufRead(uint32_t addr, uint8_t *pbuf, uint32_t len)
{
    uint32_t i;
    FLASH_CS_LOW();
    FLASH_SPI_RWByte(GD25_READ_DATA);
    FLASH_SPI_RWByte((addr >> 16) & 0xFFU);
    FLASH_SPI_RWByte((addr >> 8) & 0xFFU);
    FLASH_SPI_RWByte(addr & 0xFFU);

    for(i = 0; i < len; i++)
    {
        pbuf[i] = FLASH_SPI_RWByte(0xFF);
    }
    FLASH_CS_HIGH();
}


