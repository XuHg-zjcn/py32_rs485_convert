#include "py32f0xx_ll_bus.h"
#include "py32f0xx_ll_gpio.h"
#include "py32f0xx_ll_usart.h"
#include "ringbuff.h"
#include "manchester.h"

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

RingBuff rb_dec; //已解码
RingBuff rb_enc; //待译码

static void USART1Init()
{
  LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOA);
  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_USART1);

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
    data = LL_USART_ReceiveData8(USART2);
    if(RX1tmp == -1){
      RX1tmp = data;
    }else{
      uint16_t comb = (RX1tmp | (data<<8));
      int dec = Manchester_decode_byte(comb);
      if(dec > 0){
	if(LL_USART_IsEnabledIT_TXE(USART2)){
	  ringPut(&rb_dec, dec);
	}else{
          LL_USART_TransmitData8(USART2, dec);
	  LL_USART_EnableIT_TXE(USART2);
	}
      }
      RX1tmp = -1;
    }
  }
  if(LL_USART_IsActiveFlag_TXE(USART1)){
    if(TX1tmp >= 0){
      LL_USART_TransmitData8(USART1, TX1tmp);
      TX1tmp = -1;
    }else{
      int data_g = ringGet(&rb_enc);
      if(data_g >= 0){
        uint16_t encoded = Manchester_encode_byte(data_g);
	LL_USART_TransmitData8(USART1, encoded&0xff);
	TX1tmp = (encoded>>8);
      }else{
	LL_USART_DisableIT_TXE(USART1);
      }
    }
  }
}

void USART2_IRQHandler(void)
{
  uint8_t data;
  if(LL_USART_IsActiveFlag_RXNE(USART2)){
    data = LL_USART_ReceiveData8(USART2);
    if(LL_USART_IsEnabledIT_TXE(USART1)){
      ringPut(&rb_enc, data);
    }else{
      uint16_t encoded = Manchester_encode_byte(data);
      LL_USART_TransmitData8(USART1, encoded&0xff);
      TX1tmp = (encoded>>8);
      LL_USART_EnableIT_TXE(USART1);
    }
  }
  if(LL_USART_IsActiveFlag_TXE(USART2)){
    int data_g = ringGet(&rb_dec);
    if(data_g >= 0){
      LL_USART_TransmitData8(USART2, data_g);
    }else{
      LL_USART_DisableIT_TXE(USART2);
    }
  }
  /*if(LL_USART_IsActiveFlag_RXNE(USART2)){
    data = LL_USART_ReceiveData8(USART2);
    if(LL_USART_IsActiveFlag_TXE(USART1)){
      LL_USART_TransmitData8(USART1, data);
    }
  }*/
}
