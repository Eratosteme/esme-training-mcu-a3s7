/**
 ***********************************************************************************************************************
 * Company: Esme Sudria
 * Project: Projet Esme
 *
 ***********************************************************************************************************************
 * @file      main.c
 *
 * @author    Jean DEBAINS
 * @date      14/06/2023
 *
 * @version   0.0.0
 *
 * @brief     Main program entry point
 *
 * @remark    Coding Language: C
 *
 * @copyright Copyright (c) 2024 This software is used for education proposal
 *
 ***********************************************************************************************************************
 */



/**********************************************************************************************************************/
/* INCLUDE FILES                                                                                                      */
/**********************************************************************************************************************/
#include <stdio.h>
#include "Common.h"


/*********************************/
/* HARDWARE INCLUDES             */
/*********************************/
#include "ISR.h"
#include "CLOCK.h"
#include "ADC.h"
#include "TIMER.h"
#include "EUSART.h"
#include "I2CM.h"

// Add the required includes for the hardware modules here...

#include "GPIO.h"
/*********************************/
/* DRIVER INCLUDES               */
/*********************************/
#include "LCD.h"

// Add the required includes for the driver modules here...

#include "MCP9700.h"   // Driver Capteur
#include "SERP.h"
/*********************************/
/* APPLICATION INCLUDES          */
/*********************************/
// Add the required includes for the application modules here...

#include "AppManager.h"
/**********************************************************************************************************************/
/* INCLUDE FILES                                                                                                      */
/**********************************************************************************************************************/


/**********************************************************************************************************************/
/* START FUNCTION                                                                                                     */
/**********************************************************************************************************************/
void main(void)
{
  // WDT operating mode ? WDT Disabled:
  #pragma config WDTE = OFF
  // Low-voltage programming enabled:
  #pragma config LVP = ON
  // Enable the Global Interrupts
  ISR_GlobalInterruptEnable();
  // Enable the Peripheral Interrupts:
  ISR_PeripheralInterruptEnable();
  // Begin of the Init:
  CMN_vidInitialize();

  /*********************************/
  /* HARDWARE INITIALIZATIONS      */
  /*********************************/
  CLOCK_vidInitialize();
  EUSART_vidInitialize();
  
  // INITIALISATION ADC (Configure la broche définie dans ADC_cfg.h)
  ADC_vidInitialize(); 
  
  TIM0_vidInitialize();
  I2CM_vidInitalize();
  GPIO_initialize();

  /*********************************/
  /* DRIVER INITIALIZATIONS        */
  /*********************************/
  LCD_vidInitialize();
  MCP9700_Init();
  SERP_vidInitialize();

  /*********************************/
  /* APPLICATION INITIALIZATIONS   */
  /*********************************/
  // Add your initialization function here for the application modules...
  //GPIO_registerBtnCallback(AppManager_btnAppCallBack);
  AppManager_init();
  
  CMN_vidEndInit();
  
  // Main program loop
  AppManager_run();
  
  CMN_abortAll();
}