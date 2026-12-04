//#############################################################################
//
// FILE:   empty_sysconfig_main.c
//
// TITLE:  Empty Pinmux Example
//
//! \addtogroup driver_example_list
//! <h1> Empty SysCfg & Driverlib Example </h1>
//!
//! This example is an empty project setup for SysConfig and Driverlib 
//! development.
//
//#############################################################################
//
//
// $Copyright:
// Copyright (C) 2026 Texas Instruments Incorporated - http://www.ti.com/
//
// Redistribution and use in source and binary forms, with or without 
// modification, are permitted provided that the following conditions 
// are met:
// 
//   Redistributions of source code must retain the above copyright 
//   notice, this list of conditions and the following disclaimer.
// 
//   Redistributions in binary form must reproduce the above copyright
//   notice, this list of conditions and the following disclaimer in the 
//   documentation and/or other materials provided with the   
//   distribution.
// 
//   Neither the name of Texas Instruments Incorporated nor the names of
//   its contributors may be used to endorse or promote products derived
//   from this software without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
// $
//#############################################################################


//
// Included Files
//
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "c2000ware_libraries.h"

#define RX_BUFFER_SIZE 64U

volatile uint16_t rxBuffer[RX_BUFFER_SIZE];
volatile uint16_t rxWriteIndex = 0U;
volatile uint16_t rxReadIndex = 0U;
static uint16_t rxPreviousByte = 0U;
static uint16_t rxHavePreviousByte = 0U;

//
// Main
//
void main(void)
{
	
    //
    // Initialize device clock and peripherals
    //
    Device_init();

    //
    // Disable pin locks and enable internal pull-ups.
    //
    Device_initGPIO();

    //
    // Initialize PIE and clear PIE registers. Disables CPU interrupts.
    //
    Interrupt_initModule();

    //
    // Initialize the PIE vector table with pointers to the shell Interrupt
    // Service Routines (ISR).
    //
    Interrupt_initVectorTable();

    //
    // Configure ePWM1, ePWM2, and TZ GPIOs/Modules
    //
    Board_init();

    //
    // C2000Ware Library initialization
    //
    C2000Ware_libraries_init();

    //
    // Enable Global Interrupt (INTM) and real time interrupt (DBGM)
    //
    EINT;
    ERTM;

    // Enter code here

    //
    // IDLE loop. Just sit and loop forever (optional):
    //
    for(;;)
    {
        GPIO_togglePin(led);
        DEVICE_DELAY_US(1000000U);
    }
}

__interrupt void INT_mySCI0_RX_ISR(void)
{
    while(SCI_getRxFIFOStatus(mySCI0_BASE) != SCI_FIFO_RX0)
    {
        uint16_t receivedByte = SCI_readCharNonBlocking(mySCI0_BASE);

        rxBuffer[rxWriteIndex] = receivedByte;
        rxWriteIndex = (uint16_t)((rxWriteIndex + 1U) % RX_BUFFER_SIZE);

        if(rxReadIndex == rxWriteIndex)
        {
            rxReadIndex = (uint16_t)((rxReadIndex + 1U) % RX_BUFFER_SIZE);
        }

        if(rxHavePreviousByte && rxPreviousByte == 0x01U && receivedByte == 0x01U)
        {
            SCI_writeCharBlockingFIFO(mySCI0_BASE, 0x11U);
            SCI_writeCharBlockingFIFO(mySCI0_BASE, 0x11U);
        }

        if(rxHavePreviousByte && rxPreviousByte == 0x02U && receivedByte == 0x07U)
        {
            GPIO_writePin(relay_inv, 1U);
        }

        if(rxHavePreviousByte && rxPreviousByte == 0x02U && receivedByte == 0x08U)
        {
            GPIO_writePin(relay_inv, 0U);
        }

        if(rxHavePreviousByte && rxPreviousByte == 0x03U && receivedByte == 0x07U)
        {
            GPIO_writePin(relay_grd, 1U);
        }

        if(rxHavePreviousByte && rxPreviousByte == 0x03U && receivedByte == 0x08U)
        {
            GPIO_writePin(relay_grd, 0U);
        }

        if(rxHavePreviousByte && rxPreviousByte == 0x04U && receivedByte == 0x00U)
        {
            GPIO_writePin(relay_inv, 0U);
            GPIO_writePin(relay_grd, 0U);
        }

        rxPreviousByte = receivedByte;
        rxHavePreviousByte = 1U;
    }

    SCI_clearInterruptStatus(mySCI0_BASE,
                            SCI_INT_RXFF | SCI_INT_RXERR |
                            SCI_INT_FE | SCI_INT_OE | SCI_INT_PE);
    Interrupt_clearACKGroup(INT_mySCI0_RX_INTERRUPT_ACK_GROUP);
}

__interrupt void INT_mySCI0_TX_ISR(void)
{
    SCI_clearInterruptStatus(mySCI0_BASE, SCI_INT_TXFF);
    Interrupt_clearACKGroup(INT_mySCI0_TX_INTERRUPT_ACK_GROUP);
}

//
// End of File
//
