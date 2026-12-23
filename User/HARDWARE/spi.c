#include "spi.h"

SPI_HandleTypeDef hspi1;

/**
 * @brief SPI1 + Flash CS引脚初始化
 */
void FLASH_SPI_Init(void)
{
    GPIO_InitTypeDef gpio_cfg = {0};

    // 时钟使能
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_SPI1_CLK_ENABLE();

    // PA15 CS 推挽输出
    gpio_cfg.Pin = MCU_FLASH_CS_GPIO_PIN;
    gpio_cfg.Mode = GPIO_MODE_OUTPUT_PP;
    gpio_cfg.Pull = GPIO_PULLUP;
    gpio_cfg.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(MCU_FLASH_CS_GPIO_PORT, &gpio_cfg);
    FLASH_CS_HIGH();

    // PB3 SCK PB4 MISO PB5 MOSI SPI1 AF5
    gpio_cfg.Pin = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
    gpio_cfg.Mode = GPIO_MODE_AF_PP;
    gpio_cfg.Pull = GPIO_NOPULL;
    gpio_cfg.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio_cfg.Alternate = GPIO_AF5_SPI1;
    HAL_GPIO_Init(GPIOB, &gpio_cfg);

    // SPI1  CPOL=1 CPHA=2
    hspi1.Instance = SPI1;
    hspi1.Init.Mode = SPI_MODE_MASTER;
    hspi1.Init.Direction = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
    hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
    hspi1.Init.NSS = SPI_NSS_SOFT;
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi1.Init.CRCPolynomial = 7;
    if (HAL_SPI_Init(&hspi1) != HAL_OK)
    {
        while(1);
    }
}
