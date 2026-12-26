// nano-128db48: the Nano's pin numbers on DxCore 1.6.2, for the AVR128DB48.
//
// 0 to 21 are the Nano's D0 to D13 and A0 to A7. All 41 MCU pins follow from 22
// in port order: DxCore needs a USART's RX to be numbered TX + 1, and SCL SDA + 1,
// which the Nano's order breaks. A header pin therefore has two numbers, its Nano
// number and its PIN_Pxn, and both work.
//
// The peripheral definitions are from DxCore's 48pin-standard variant,
// (C) Spence Konde 2021, LGPL-2.1. SPDX-License-Identifier: LGPL-2.1-only

#ifndef Pins_Arduino_h
#define Pins_Arduino_h
#include <avr/pgmspace.h>
#include "timers.h"

#define NANO_128DB48_PINOUT
#define NONCANONICAL_PIN_NUMBERS

// X(port, bit, PWM timer)
#define NANO_PINS(X) \
  X(C, 5, NOT_ON_TIMER)   /* D0 */ \
  X(C, 4, NOT_ON_TIMER)   /* D1 */ \
  X(A, 0, NOT_ON_TIMER)   /* D2 */ \
  X(F, 5, TIMERB1)        /* D3 */ \
  X(C, 6, NOT_ON_TIMER)   /* D4 */ \
  X(B, 2, NOT_ON_TIMER)   /* D5 */ \
  X(F, 4, TIMERB0)        /* D6 */ \
  X(A, 1, NOT_ON_TIMER)   /* D7 */ \
  X(E, 3, NOT_ON_TIMER)   /* D8 */ \
  X(B, 0, NOT_ON_TIMER)   /* D9 */ \
  X(B, 1, NOT_ON_TIMER)   /* D10 */ \
  X(E, 0, NOT_ON_TIMER)   /* D11 */ \
  X(E, 1, NOT_ON_TIMER)   /* D12 */ \
  X(E, 2, NOT_ON_TIMER)   /* D13 */ \
  X(D, 3, NOT_ON_TIMER)   /* A0 */ \
  X(D, 2, NOT_ON_TIMER)   /* A1 */ \
  X(D, 1, NOT_ON_TIMER)   /* A2 */ \
  X(D, 0, NOT_ON_TIMER)   /* A3 */ \
  X(F, 2, NOT_ON_TIMER)   /* A4 */ \
  X(F, 3, NOT_ON_TIMER)   /* A5 */ \
  X(D, 4, NOT_ON_TIMER)   /* A6 */ \
  X(D, 5, NOT_ON_TIMER)   /* A7 */

#define MCU_PINS(X) \
  X(A, 0, NOT_ON_TIMER) \
  X(A, 1, NOT_ON_TIMER) \
  X(A, 2, NOT_ON_TIMER) \
  X(A, 3, NOT_ON_TIMER) \
  X(A, 4, TIMERD0) \
  X(A, 5, TIMERD0) \
  X(A, 6, TIMERD0) \
  X(A, 7, TIMERD0) \
  X(B, 0, NOT_ON_TIMER) \
  X(B, 1, NOT_ON_TIMER) \
  X(B, 2, NOT_ON_TIMER) \
  X(B, 3, NOT_ON_TIMER) \
  X(B, 4, NOT_ON_TIMER) \
  X(B, 5, NOT_ON_TIMER) \
  X(C, 0, TIMERB2) \
  X(C, 1, TIMERB3) \
  X(C, 2, NOT_ON_TIMER) \
  X(C, 3, NOT_ON_TIMER) \
  X(C, 4, NOT_ON_TIMER) \
  X(C, 5, NOT_ON_TIMER) \
  X(C, 6, NOT_ON_TIMER) \
  X(C, 7, NOT_ON_TIMER) \
  X(D, 0, NOT_ON_TIMER) \
  X(D, 1, NOT_ON_TIMER) \
  X(D, 2, NOT_ON_TIMER) \
  X(D, 3, NOT_ON_TIMER) \
  X(D, 4, NOT_ON_TIMER) \
  X(D, 5, NOT_ON_TIMER) \
  X(D, 6, DACOUT) \
  X(D, 7, NOT_ON_TIMER) \
  X(E, 0, NOT_ON_TIMER) \
  X(E, 1, NOT_ON_TIMER) \
  X(E, 2, NOT_ON_TIMER) \
  X(E, 3, NOT_ON_TIMER) \
  X(F, 0, NOT_ON_TIMER) \
  X(F, 1, NOT_ON_TIMER) \
  X(F, 2, NOT_ON_TIMER) \
  X(F, 3, NOT_ON_TIMER) \
  X(F, 4, TIMERB0) \
  X(F, 5, TIMERB1) \
  X(F, 6, NOT_ON_TIMER)

#define PIN_PA0 22
#define PIN_PA1 23
#define PIN_PA2 24
#define PIN_PA3 25
#define PIN_PA4 26
#define PIN_PA5 27
#define PIN_PA6 28
#define PIN_PA7 29
#define PIN_PB0 30
#define PIN_PB1 31
#define PIN_PB2 32
#define PIN_PB3 33
#define PIN_PB4 34
#define PIN_PB5 35
#define PIN_PC0 36
#define PIN_PC1 37
#define PIN_PC2 38
#define PIN_PC3 39
#define PIN_PC4 40
#define PIN_PC5 41
#define PIN_PC6 42
#define PIN_PC7 43
#define PIN_PD0 44
#define PIN_PD1 45
#define PIN_PD2 46
#define PIN_PD3 47
#define PIN_PD4 48
#define PIN_PD5 49
#define PIN_PD6 50
#define PIN_PD7 51
#define PIN_PE0 52
#define PIN_PE1 53
#define PIN_PE2 54
#define PIN_PE3 55
#define PIN_PF0 56
#define PIN_PF1 57
#define PIN_PF2 58
#define PIN_PF3 59
#define PIN_PF4 60
#define PIN_PF5 61
#define PIN_PF6 62

#define PINS_COUNT 63
#define NUM_ANALOG_INPUTS 18
#if !defined(LED_BUILTIN)
  #define LED_BUILTIN 13
#endif
#ifdef CORE_ATTACH_OLD
  #define EXTERNAL_NUM_INTERRUPTS 47
#endif

// ADC channels: AIN0 to AIN7 on port D, AIN8 to AIN11 on E, AIN16 to AIN21 on F.
#define digitalPinToAnalogInput(p) \
  ((p) >= PIN_PF0 && (p) <= PIN_PF5 ? (p) - PIN_PF0 + 16 \
   : (p) >= PIN_PD0 && (p) < PIN_PF0 ? (p) - PIN_PD0 \
   : (p) >= 14 && (p) <= 17 ? 17 - (p)       /* A0 to A3: PD3 to PD0 */ \
   : (p) == 18 || (p) == 19 ? (p)            /* A4, A5: PF2, PF3 */ \
   : (p) == 20 || (p) == 21 ? (p) - 16       /* A6, A7: PD4, PD5 */ \
   : (p) == 3 ? 21 : (p) == 6 ? 20           /* D3, D6: PF5, PF4 */ \
   : (p) == 8 ? 11                           /* D8: PE3 */ \
   : (p) >= 11 && (p) <= 13 ? (p) - 3        /* D11 to D13: PE0 to PE2 */ \
   : NOT_A_PIN)
#define analogChannelToDigitalPin(c) \
  ((c) < 12 ? (c) + PIN_PD0 : (c) >= 16 && (c) <= 21 ? (c) - 16 + PIN_PF0 : NOT_A_PIN)
#define analogInputToDigitalPin(p) analogChannelToDigitalPin((p) & 0x7F)
#define digitalOrAnalogPinToDigital(p) \
  (((p) & 0x80) ? analogChannelToDigitalPin((p) & 0x7F) : (p) < PINS_COUNT ? (p) : NOT_A_PIN)
#define portToPinZero(port) \
  ((port) == PA ? PIN_PA0 : (port) == PB ? PIN_PB0 : (port) == PC ? PIN_PC0 \
   : (port) == PD ? PIN_PD0 : (port) == PE ? PIN_PE0 : (port) == PF ? PIN_PF0 : NOT_A_PIN)

// PWM on D3, D5, D6, D9 and D10, as on the Nano Every: TCA1 on port B, TCB0 on PF4
// and TCB1 on PF5.
#define TCA0_PINS PORTMUX_TCA0_PORTC_gc
#define TCA1_PINS 0x00
#define TCB0_PINS PORTMUX_TCB0_bm
#define TCB1_PINS PORTMUX_TCB1_bm
#define TCB2_PINS 0x00
#define TCB3_PINS PORTMUX_TCB3_bm
#define TCD0_PINS 0x00
#define PIN_TCA0_WO0_INIT PIN_PC0
#define PIN_TCA1_WO0_INIT PIN_PB0
#define PIN_TCB0_WO_INIT PIN_PF4
#define PIN_TCB1_WO_INIT PIN_PF5
#define PIN_TCB2_WO_INIT PIN_PC0
#define PIN_TCB3_WO_INIT PIN_PC1
#define PIN_TCD0_WOA_INIT PIN_PA4
#define digitalPinHasPWM(p) ((p) == 3 || (p) == 5 || (p) == 6 || (p) == 9 || (p) == 10)

// SPI0 on D11 (MOSI), D12 (MISO) and D13 (SCK): port E, its alternate pins.
#define SPI_INTERFACES_COUNT 1
#define SPI_MUX 0x01
#define PIN_SPI_MOSI PIN_PE0
#define PIN_SPI_MISO PIN_PE1
#define PIN_SPI_SCK PIN_PE2
#define PIN_SPI_SS PIN_PE3
#define SPI1_MUX 0x00
#define PIN_SPI1_MOSI PIN_PC0
#define PIN_SPI1_MISO PIN_PC1
#define PIN_SPI1_SCK PIN_PC2
#define PIN_SPI1_SS PIN_PA3

// Wire on A4 and A5. The board joins PA2 to PF2 and PA3 to PF3, so Wire1's default
// pins are the same two header pins.
#define PIN_WIRE_SDA PIN_PA2
#define PIN_WIRE_SCL PIN_PA3
#define PIN_WIRE_SDA_PINSWAP_1 PIN_PA2
#define PIN_WIRE_SCL_PINSWAP_1 PIN_PA3
#define PIN_WIRE_SDA_PINSWAP_2 PIN_PC2
#define PIN_WIRE_SCL_PINSWAP_2 PIN_PC3
#define PIN_WIRE1_SDA PIN_PF2
#define PIN_WIRE1_SCL PIN_PF3
#define PIN_WIRE1_SDA_PINSWAP_2 PIN_PB2
#define PIN_WIRE1_SCL_PINSWAP_2 PIN_PB3

// Serial is the USB bridge on USART3's alternate pins, Serial1 is D0 and D1 on
// USART1's. A MUX_DEFAULT here is an index into the port's list of pin sets.
#define Serial Serial3
#define HWSERIAL1_MUX_DEFAULT 1
#define HWSERIAL3_MUX_DEFAULT 1

#define HWSERIAL0_MUX (0x00)
#define HWSERIAL0_MUX_PINSWAP_1 (0x01 << 0)
#define HWSERIAL0_MUX_PINSWAP_NONE (0x03 << 0)
#define PIN_HWSERIAL0_TX PIN_PA0
#define PIN_HWSERIAL0_RX PIN_PA1
#define PIN_HWSERIAL0_XCK PIN_PA2
#define PIN_HWSERIAL0_XDIR PIN_PA3
#define PIN_HWSERIAL0_TX_PINSWAP_1 PIN_PA4
#define PIN_HWSERIAL0_RX_PINSWAP_1 PIN_PA5
#define PIN_HWSERIAL0_XCK_PINSWAP_1 PIN_PA6
#define PIN_HWSERIAL0_XDIR_PINSWAP_1 PIN_PA7

#define HWSERIAL1_MUX (0x00)
#define HWSERIAL1_MUX_PINSWAP_1 (0x01 << 2)
#define HWSERIAL1_MUX_PINSWAP_NONE (0x03 << 2)
#define PIN_HWSERIAL1_TX PIN_PC0
#define PIN_HWSERIAL1_RX PIN_PC1
#define PIN_HWSERIAL1_XCK PIN_PC2
#define PIN_HWSERIAL1_XDIR PIN_PC3
#define PIN_HWSERIAL1_TX_PINSWAP_1 PIN_PC4
#define PIN_HWSERIAL1_RX_PINSWAP_1 PIN_PC5
#define PIN_HWSERIAL1_XCK_PINSWAP_1 PIN_PC6
#define PIN_HWSERIAL1_XDIR_PINSWAP_1 PIN_PC7

#define HWSERIAL2_MUX (0x00)
#define HWSERIAL2_MUX_PINSWAP_1 (0x01 << 4)
#define HWSERIAL2_MUX_PINSWAP_NONE (0x03 << 4)
#define PIN_HWSERIAL2_TX PIN_PF0
#define PIN_HWSERIAL2_RX PIN_PF1
#define PIN_HWSERIAL2_XCK PIN_PF2
#define PIN_HWSERIAL2_XDIR PIN_PF3
#define PIN_HWSERIAL2_TX_PINSWAP_1 PIN_PF4
#define PIN_HWSERIAL2_RX_PINSWAP_1 PIN_PF5
#define PIN_HWSERIAL2_XCK_PINSWAP_1 NOT_A_PIN
#define PIN_HWSERIAL2_XDIR_PINSWAP_1 NOT_A_PIN

#define HWSERIAL3_MUX (0x00)
#define HWSERIAL3_MUX_PINSWAP_1 (0x01 << 6)
#define HWSERIAL3_MUX_PINSWAP_NONE (0x03 << 6)
#define PIN_HWSERIAL3_TX PIN_PB0
#define PIN_HWSERIAL3_RX PIN_PB1
#define PIN_HWSERIAL3_XCK PIN_PB2
#define PIN_HWSERIAL3_XDIR PIN_PB3
#define PIN_HWSERIAL3_TX_PINSWAP_1 PIN_PB4
#define PIN_HWSERIAL3_RX_PINSWAP_1 PIN_PB5
#define PIN_HWSERIAL3_XCK_PINSWAP_1 NOT_A_PIN
#define PIN_HWSERIAL3_XDIR_PINSWAP_1 NOT_A_PIN

#define HWSERIAL4_MUX (0x00)
#define HWSERIAL4_MUX_PINSWAP_NONE (0x03 << 0)
#define PIN_HWSERIAL4_TX PIN_PE0
#define PIN_HWSERIAL4_RX PIN_PE1
#define PIN_HWSERIAL4_XCK PIN_PE2
#define PIN_HWSERIAL4_XDIR PIN_PE3

#define PIN_A0 14
#define PIN_A1 15
#define PIN_A2 16
#define PIN_A3 17
#define PIN_A4 18
#define PIN_A5 19
#define PIN_A6 20
#define PIN_A7 21
static const uint8_t A0 = PIN_A0;
static const uint8_t A1 = PIN_A1;
static const uint8_t A2 = PIN_A2;
static const uint8_t A3 = PIN_A3;
static const uint8_t A4 = PIN_A4;
static const uint8_t A5 = PIN_A5;
static const uint8_t A6 = PIN_A6;
static const uint8_t A7 = PIN_A7;

#define AIN0 ADC_CH(0)
#define AIN1 ADC_CH(1)
#define AIN2 ADC_CH(2)
#define AIN3 ADC_CH(3)
#define AIN4 ADC_CH(4)
#define AIN5 ADC_CH(5)
#define AIN6 ADC_CH(6)
#define AIN7 ADC_CH(7)
#define AIN8 ADC_CH(8)
#define AIN9 ADC_CH(9)
#define AIN10 ADC_CH(10)
#define AIN11 ADC_CH(11)
#define AIN16 ADC_CH(16)
#define AIN17 ADC_CH(17)
#define AIN18 ADC_CH(18)
#define AIN19 ADC_CH(19)
#define AIN20 ADC_CH(20)
#define AIN21 ADC_CH(21)

#ifdef ARDUINO_MAIN
  #define PIN_PORT(port, bit, timer) P##port,
  #define PIN_BP(port, bit, timer) PIN##bit##_bp,
  #define PIN_BM(port, bit, timer) PIN##bit##_bm,
  #define PIN_TIMER(port, bit, timer) timer,
const uint8_t digital_pin_to_port[] = {NANO_PINS(PIN_PORT) MCU_PINS(PIN_PORT)};
const uint8_t digital_pin_to_bit_position[] = {NANO_PINS(PIN_BP) MCU_PINS(PIN_BP)};
const uint8_t digital_pin_to_bit_mask[] = {NANO_PINS(PIN_BM) MCU_PINS(PIN_BM)};
const uint8_t digital_pin_to_timer[] = {NANO_PINS(PIN_TIMER) MCU_PINS(PIN_TIMER)};
#endif

#endif
