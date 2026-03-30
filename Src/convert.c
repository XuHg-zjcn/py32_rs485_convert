/************************************************************************
 * Copyright (C) 2026  Xu Ruijun
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 ************************************************************************/
#include "py32f0xx_ll_bus.h"
#include "py32f0xx_ll_gpio.h"
#include "py32f0xx_ll_usart.h"
#include "ringbuff.h"
#include "manchester.h"

#define TR_GPIO   (GPIOB)
#define TR_PIN    (LL_GPIO_PIN_5)

//USART1 GPIOs
#define RX1_GPIO  (GPIOA)
#define RX1_PIN   (LL_GPIO_PIN_13)
#define RX1_AF    (LL_GPIO_AF_8)
#define TX1_GPIO  (GPIOA)
#define TX1_PIN   (LL_GPIO_PIN_14)
#define TX1_AF    (LL_GPIO_AF_1)
#define BAUDRATE1 (500000)

//USART2 GPIOs
#define RX2_GPIO  (GPIOA)
#define RX2_PIN   (LL_GPIO_PIN_3)
#define RX2_AF    (LL_GPIO_AF_4)
#define TX2_GPIO  (GPIOA)
#define TX2_PIN   (LL_GPIO_PIN_2)
#define TX2_AF    (LL_GPIO_AF_4)
#define BAUDRATE2 (250000)

#define MAX485_RXMODE()   LL_GPIO_ResetOutputPin(TR_GPIO, TR_PIN)
#define MAX485_TXMODE()   LL_GPIO_SetOutputPin(TR_GPIO, TR_PIN)
#define MAX485_ISTXMODE() LL_GPIO_IsOutputPinSet(TR_GPIO, TR_PIN)

RingBuff rb_dec; //已解码
RingBuff rb_enc; //待译码

static void USART1Init()
{
  LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOA);
  LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOB);
  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_USART1);

  MAX485_RXMODE(); //先设置电平，防止毛刺
  LL_GPIO_SetPinMode(TR_GPIO, TR_PIN, LL_GPIO_MODE_OUTPUT);
  LL_GPIO_SetPinSpeed(TR_GPIO, TR_PIN, LL_GPIO_SPEED_FREQ_HIGH);
  LL_GPIO_SetPinOutputType(TR_GPIO, TR_PIN, LL_GPIO_OUTPUT_PUSHPULL);
  LL_GPIO_SetPinPull(TR_GPIO, TR_PIN, LL_GPIO_PULL_NO);

  LL_GPIO_SetPinMode(RX1_GPIO, RX1_PIN, LL_GPIO_MODE_ALTERNATE);
  LL_GPIO_SetAFPin_8_15(RX1_GPIO, RX1_PIN, RX1_AF);
  LL_GPIO_SetPinPull(RX1_GPIO, RX1_PIN, LL_GPIO_PULL_UP);

  LL_GPIO_SetPinMode(TX1_GPIO, TX1_PIN, LL_GPIO_MODE_ALTERNATE);
  LL_GPIO_SetAFPin_8_15(TX1_GPIO, TX1_PIN, TX1_AF);
  LL_GPIO_SetPinSpeed(TX1_GPIO, TX1_PIN, LL_GPIO_SPEED_FREQ_HIGH);
  LL_GPIO_SetPinOutputType(TX1_GPIO, TX1_PIN, LL_GPIO_OUTPUT_PUSHPULL);
  LL_GPIO_SetPinPull(TX1_GPIO, TX1_PIN, LL_GPIO_PULL_UP);

  LL_USART_SetTransferDirection(USART1, LL_USART_DIRECTION_TX_RX);
  LL_USART_ConfigCharacter(USART1, LL_USART_DATAWIDTH_8B, LL_USART_PARITY_NONE, LL_USART_STOPBITS_1);
  LL_USART_SetHWFlowCtrl(USART1, LL_USART_HWCONTROL_NONE);
  LL_USART_SetOverSampling(USART1, LL_USART_OVERSAMPLING_16);
  USART1->BRR = (SystemCoreClock + BAUDRATE1/2)/BAUDRATE1;
  LL_USART_ConfigAsyncMode(USART1);
  LL_USART_EnableIT_RXNE(USART1);
  LL_USART_EnableIT_TC(USART1);
  LL_USART_EnableIT_IDLE(USART1);
  LL_USART_Enable(USART1);
  NVIC_SetPriority(USART1_IRQn, 0);
  NVIC_EnableIRQ(USART1_IRQn);
}

static void USART2Init()
{
  LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOA);
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART2);

  LL_GPIO_SetPinMode(RX2_GPIO, RX2_PIN, LL_GPIO_MODE_ALTERNATE);
  LL_GPIO_SetAFPin_0_7(RX2_GPIO, RX2_PIN, RX2_AF);
  LL_GPIO_SetPinPull(RX2_GPIO, RX2_PIN, LL_GPIO_PULL_UP);

  LL_GPIO_SetPinMode(TX2_GPIO, TX2_PIN, LL_GPIO_MODE_ALTERNATE);
  LL_GPIO_SetAFPin_0_7(TX2_GPIO, TX2_PIN, TX2_AF);
  LL_GPIO_SetPinSpeed(TX2_GPIO, TX2_PIN, LL_GPIO_SPEED_FREQ_HIGH);
  LL_GPIO_SetPinOutputType(TX2_GPIO, TX2_PIN, LL_GPIO_OUTPUT_PUSHPULL);
  LL_GPIO_SetPinPull(TX2_GPIO, TX2_PIN, LL_GPIO_PULL_UP);

  LL_USART_SetTransferDirection(USART2, LL_USART_DIRECTION_TX_RX);
  LL_USART_ConfigCharacter(USART2, LL_USART_DATAWIDTH_8B, LL_USART_PARITY_NONE, LL_USART_STOPBITS_1);
  LL_USART_SetHWFlowCtrl(USART2, LL_USART_HWCONTROL_NONE);
  LL_USART_SetOverSampling(USART2, LL_USART_OVERSAMPLING_16);
  USART2->BRR = (SystemCoreClock + BAUDRATE2/2)/BAUDRATE2;
  LL_USART_ConfigAsyncMode(USART2);
  LL_USART_EnableIT_RXNE(USART2);
  LL_USART_Enable(USART2);
  NVIC_SetPriority(USART2_IRQn, 0);
  NVIC_EnableIRQ(USART2_IRQn);
}

void convertInit()
{
  ringInit(&rb_enc);
  ringInit(&rb_dec);
  USART1Init();
  USART2Init();
}

int TX1tmp = -1;
int RX1tmp = -1;

void USART1_IRQHandler(void)
{
  uint8_t data;
  if(LL_USART_IsActiveFlag_RXNE(USART1)){
    data = LL_USART_ReceiveData8(USART1);
    if(RX1tmp < 0){
      RX1tmp = data;
    }else{
      if(MANCHESTER_ISOK(RX1tmp, data)){
	uint8_t dec = MANCHESTER_DEC(RX1tmp, data);
	ringPut(&rb_dec, dec);
	LL_USART_EnableIT_TXE(USART2);
      }
      RX1tmp = -1;
    }
  }
  if(LL_USART_IsEnabledIT_TXE(USART1) && LL_USART_IsActiveFlag_TXE(USART1)){
    if(TX1tmp >= 0){
      LL_USART_TransmitData8(USART1, TX1tmp);
      TX1tmp = -1;
    }else{
      int data_g = ringGet(&rb_enc);
      if(data_g >= 0){
        MAX485_TXMODE();
	uint8_t enc_l = MANCHESTER_ENC_L(data_g);
	LL_USART_TransmitData8(USART1, enc_l);
	TX1tmp = MANCHESTER_ENC_H(data_g);
      }else{
	LL_USART_DisableIT_TXE(USART1);
      }
    }
  }
  if(LL_USART_IsActiveFlag_TC(USART1)){
    LL_USART_ClearFlag_TC(USART1);
    if(LL_USART_IsActiveFlag_IDLE(USART2)){ //USART2接收空闲状态，不再接收新字节
      MAX485_RXMODE();
    }
  }
  if(LL_USART_IsActiveFlag_IDLE(USART1)){ //USART1接收空闲状态
    LL_USART_ClearFlag_IDLE(USART1);
    RX1tmp = -1; //清除接收的单个字节
  }
}

void USART2_IRQHandler(void)
{
  uint8_t data;
  if(LL_USART_IsActiveFlag_RXNE(USART2)){
    data = LL_USART_ReceiveData8(USART2);
    ringPut(&rb_enc, data);
    LL_USART_EnableIT_TXE(USART1);
  }
  if(LL_USART_IsEnabledIT_TXE(USART2) && LL_USART_IsActiveFlag_TXE(USART2)){
    int data_g = ringGet(&rb_dec);
    if(data_g >= 0){
      LL_USART_TransmitData8(USART2, data_g);
    }else{
      LL_USART_DisableIT_TXE(USART2);
    }
  }
}
