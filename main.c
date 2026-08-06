#include <stdint.h>
#include <stdbool.h>

typedef int8_t  i8;
typedef int16_t i16;
typedef int32_t i32;

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;

#define PIN(prt, num) ((((prt) - 'A') << 8) | (num))
#define PINNUM(pin) (pin & 0xff)
#define PINPRT(pin) (pin >> 8)

typedef struct rcc {
  volatile u32 CR, CFGR, CIR, APB2RSTR, APB1RSTR, AHBENR, APB2ENR, APB1ENR, BDCR, CSR;
} rcc;
#define RCC ((rcc*)0x40021000)

typedef struct gpio {
  volatile u32 CRL, CRH, IDR, ODR, BSRR, BRR, LCKR;
} gpio;
#define GPIO(prt) (gpio*)(0x40010800 + sizeof(gpio) * (prt - 'A'))
typedef enum GPIOx_CRL_ODR {
  out_10MHz_pushpull  = 0b00010,
  out_2MHz_pushpull   = 0b00100,
  out_50MHz_pushpull  = 0b00110,
  out_10MHz_opendrain = 0b01010,
  out_2MHz_opendrain  = 0b01100,
  out_50MHz_opendrain = 0b01110,

  altout_10MHz_pushpull  = 0b10010,
  altout_2MHz_pushpull   = 0b10100,
  altout_50MHz_pushpull  = 0b10110,
  altout_10MHz_opendrain = 0b11010,
  altout_2MHz_opendrain  = 0b11100,
  altout_50MHz_opendrain = 0b11110,

  in_analog   = 0b00000,
  in_float    = 0b01000, // dflt at reset
  in_pulldown = 0b10000,
  in_pullup   = 0b10001,
} GPIOx_CRL_ODR;
//void GPIO_configure_pin(u8 prt, u8 pin, GPIOx_CRL_ODR CR_ODR_config) {
//  gpio* GPIOx = GPIO(prt);
//  volatile u32* GPIOx_CR = pin < 8 ? &GPIOx->CRL : &GPIOx->CRH;
//  *GPIOx_CR = (u32)((CR_ODR_config >> 1));
//  GPIOx->ODR = (u32)((CR_ODR_config & 1) << pin);
//}

//static inline void wait([[gnu::__unused__]] u32 n) {
//  while (--n);
//}

int main(void) {
  RCC->APB2ENR |= 1<<2; // enable GPIOA clock
  gpio* GPIOA = GPIO('A');
  GPIOA->CRL = 0x22222222;
  u32 n = 0;
  u32 cnt;
  while (1) {
    GPIOA->ODR = (GPIOA->ODR & 0xFFFFFF00)
               | (       ++n & 0x000000FF);
    cnt = 10000;
    while (--cnt);
  }
}

extern u8 _estack;
void handler_dflt(void) { while(1); }
[[gnu::noreturn]] void handler_Reset(void) {
  extern i32 _sbss, _ebss, _sdata, _edata, _sidata;
  
  for (i32* dst = &_sbss;
       dst < &_ebss;
       ++dst) {
    *dst = 0;
  }
  for (i32* dst = &_sdata, *src = &_sidata;
       dst < &_edata;
       ++dst, ++src) {
    *dst = *src;
  }

  main();

  while (1);
}
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_NMI(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_HardFault(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_MemManage(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_BusFault(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_UsageFault(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_SVCall(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DebugMonitor(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_PendSV(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_SysTick(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_WWDG(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_PVD(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TAMPER(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_RTC(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_FLASH(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_RCC(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_EXTI1(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_EXTI2(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_EXTI3(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_EXTI4(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA1_Channel1(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA1_Channel2(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA1_Channel3(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA1_Channel4(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA1_Channel5(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA1_Channel6(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA1_Channel7(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_ADC1_2(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_USB_HP_CAN_TX(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_USB_LP_CAN_RX0(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_CAN_RX1(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_CAN_SCE(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_EXTI9_5(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM1_BRK(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM1_UP(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM1_TRG_ROOM(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM1_CC(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM2(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM3(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM4(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_I2C1_EV(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_I2C1_ER(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_I2C2_EV(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_I2C2_ER(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_SPI1(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_SPI2(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_USART1(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_USART2(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_USART3(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_EXTI15_10(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_RTCAlarm(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_USBWakeup(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM8_BRK(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM8_UP(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM8_TRG_ROOM(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM8_CC(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_ADC3(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_FSMC(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_SDIO(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM5(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_SPI3(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_UART4(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_UART5(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM6(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_TIM7(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA2_Channel1(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA2_Channel2(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA2_Channel3(void);
[[gnu::weak, gnu::alias("handler_dflt")]] void handler_DMA2_Channel4_5(void);
[[gnu::section(".vectors")]] u32 tab[0x12c/4] = {
  [0x000/4] = (u32)&_estack,
  [0x004/4] = (u32)handler_Reset,
  [0x008/4] = (u32)handler_NMI,
  [0x00C/4] = (u32)handler_HardFault,
  [0x010/4] = (u32)handler_MemManage,
  [0x014/4] = (u32)handler_BusFault,
  [0x018/4] = (u32)handler_UsageFault,
  /* reserved */
  [0x02C/4] = (u32)handler_SVCall,
  [0x030/4] = (u32)handler_DebugMonitor,
  /* reserved */
  [0x038/4] = (u32)handler_PendSV,
  [0x03C/4] = (u32)handler_SysTick,
  [0x040/4] = (u32)handler_WWDG,
  [0x044/4] = (u32)handler_PVD,
  [0x048/4] = (u32)handler_TAMPER,
  [0x04c/4] = (u32)handler_RTC,
  [0x050/4] = (u32)handler_FLASH,
  [0x054/4] = (u32)handler_RCC,
  [0x058/4] = (u32)handler_EXTI1,
  [0x05c/4] = (u32)handler_EXTI2,
  [0x060/4] = (u32)handler_EXTI3,
  [0x064/4] = (u32)handler_EXTI4,
  [0x068/4] = (u32)handler_DMA1_Channel1,
  [0x06c/4] = (u32)handler_DMA1_Channel2,
  [0x070/4] = (u32)handler_DMA1_Channel3,
  [0x074/4] = (u32)handler_DMA1_Channel4,
  [0x078/4] = (u32)handler_DMA1_Channel5,
  [0x07c/4] = (u32)handler_DMA1_Channel6,
  [0x080/4] = (u32)handler_DMA1_Channel7,
  [0x084/4] = (u32)handler_ADC1_2,
  [0x088/4] = (u32)handler_USB_HP_CAN_TX,
  [0x08c/4] = (u32)handler_USB_LP_CAN_RX0,
  [0x090/4] = (u32)handler_CAN_RX1,
  [0x094/4] = (u32)handler_CAN_SCE,
  [0x098/4] = (u32)handler_EXTI9_5,
  [0x09c/4] = (u32)handler_TIM1_BRK,
  [0x0a0/4] = (u32)handler_TIM1_UP,
  [0x0a4/4] = (u32)handler_TIM1_TRG_ROOM,
  [0x0a8/4] = (u32)handler_TIM1_CC,
  [0x0ac/4] = (u32)handler_TIM2,
  [0x0b0/4] = (u32)handler_TIM3,
  [0x0b4/4] = (u32)handler_TIM4,
  [0x0b8/4] = (u32)handler_I2C1_EV,
  [0x0bc/4] = (u32)handler_I2C1_ER,
  [0x0c0/4] = (u32)handler_I2C2_EV,
  [0x0c4/4] = (u32)handler_I2C2_ER,
  [0x0c8/4] = (u32)handler_SPI1,
  [0x0cc/4] = (u32)handler_SPI2,
  [0x0d0/4] = (u32)handler_USART1,
  [0x0d4/4] = (u32)handler_USART2,
  [0x0d8/4] = (u32)handler_USART3,
  [0x0dc/4] = (u32)handler_EXTI15_10,
  [0x0e0/4] = (u32)handler_RTCAlarm,
  [0x0e4/4] = (u32)handler_USBWakeup,
  [0x0e8/4] = (u32)handler_TIM8_BRK,
  [0x0ec/4] = (u32)handler_TIM8_UP,
  [0x0f0/4] = (u32)handler_TIM8_TRG_ROOM,
  [0x0f4/4] = (u32)handler_TIM8_CC,
  [0x0f8/4] = (u32)handler_ADC3,
  [0x0fc/4] = (u32)handler_FSMC,
  [0x100/4] = (u32)handler_SDIO,
  [0x104/4] = (u32)handler_TIM5,
  [0x108/4] = (u32)handler_SPI3,
  [0x10c/4] = (u32)handler_UART4,
  [0x110/4] = (u32)handler_UART5,
  [0x114/4] = (u32)handler_TIM6,
  [0x118/4] = (u32)handler_TIM7,
  [0x11c/4] = (u32)handler_DMA2_Channel1,
  [0x120/4] = (u32)handler_DMA2_Channel2,
  [0x124/4] = (u32)handler_DMA2_Channel3,
  [0x128/4] = (u32)handler_DMA2_Channel4_5,
};
