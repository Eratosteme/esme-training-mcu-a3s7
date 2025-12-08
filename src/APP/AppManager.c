/**
 ***********************************************************************************************************************
 * Company: Esme Sudria
 * Project: Projet Esme
 *
 ***********************************************************************************************************************
 * @file      AppManager.h
 *
 * @author    Marceau PERRIN
 * @date      Wednesday, November 21, 2025.
 *
 * @version   0.0.0
 *
 * @brief     Main application
 * @details   Handle the current state of the application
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
#include "AppManager.h"
#include <stdio.h>
#include <stdlib.h> // pour abs()
#include "Common.h"
#include "GPIO.h"
#include "CLOCK.h"
#include "MCP9700.h" // Inclusion du driver
#include "SERP.h"

/**********************************************************************************************************************/
/* PRIVATE VARIABLES                                                                                                  */
/**********************************************************************************************************************/
/**
 * @brief a global variable to store the current state of the App
 */
static AppManager_appState currentState = AppManager_APPSTATUS_INIT;
/**
 * @brief a global variable to store if a button has been pressed
 */
static volatile bool buttonClicked = false;

/**********************************************************************************************************************/
/* PRIVATE FUNCTIONS PROTOTYPES                                                                                       */
/**********************************************************************************************************************/

static void AppManager_modeNormal(void);
static void AppManager_modeBlink(void);
static void AppManager_modeTemperature(void);
static void AppManager_modeBlinkTemp(void);
static void AppManager_modeSleep(void);

/**********************************************************************************************************************/
/* PRIVATE FUNCTION DEFINITIONS                                                                                       */
/**********************************************************************************************************************/
/**
 * @brief Function called by AppManager in normal mode, doesn't do anything
 */
static void AppManager_modeNormal(void)
{
  /*GPIO_setGpioHigh(); // AppManager_Normal replaced by blink temp mode
  CMN_systemPrintf("State: NORMAL\r\n");
  __delay_ms(500);*/
  // Lecture capteur
  int16_t temp = MCP9700_GetDeciCelsius();
  
  static bool led = false;
  led ? GPIO_setGpioHigh() : GPIO_setGpioLow();
  led = !led;
  
  if(temp == -9999) {
      CMN_systemPrintf("Temp: ERROR (ADC Timeout)\r\n");
  } else {
      // Affichage avec virgule (division entière / 10 et modulo % 10)
      CMN_systemPrintf("Temp: %d.%d C\r\n", (temp / 10), abs(temp % 10));
      char myMsg[12];
      sprintf(myMsg, "%11d", temp);
      SERP_enuSendMessage(SERP_ID_TX_CUSTOM_MSG, (uint8_t*)myMsg, 11);
  }
  __delay_ms(500);
}

/**
 * @brief Function called by AppManager in blink mode, blink the led
 */
static void AppManager_modeBlink(void)
{
  static bool led = false;
  led ? GPIO_setGpioHigh() : GPIO_setGpioLow();
  led = !led;
  CMN_systemPrintf("State: BLINK\r\n");
  __delay_ms(500);
}

/**
 * @brief Function called by AppManager in Temperature mode, get the temperature
 * and display it both on the LCD and using SERP
 */
static void AppManager_modeTemperature(void)
{
  // Lecture capteur
  int16_t temp = MCP9700_GetDeciCelsius();
  
  if(temp == -9999) {
      CMN_systemPrintf("Temp: ERROR (ADC Timeout)\r\n");
  } else {
      // Affichage avec virgule (division entière / 10 et modulo % 10)
      CMN_systemPrintf("Temp: %d.%d C\r\n", (temp / 10), abs(temp % 10));
  }
  __delay_ms(500);
}

/**
 * @brief Function called by AppManager in Temperature mode, get the temperature
 * and display it both on the LCD and using SERP while blinking
 */
static void AppManager_modeBlinkTemp(void)
{
  static bool led = false;
  led ? GPIO_setGpioHigh() : GPIO_setGpioLow();
  led = !led;
  
  int16_t temp = MCP9700_GetDeciCelsius();
  
  if(temp == -9999) {
      CMN_systemPrintf("Blink & Temp: Error\r\n");
  } else {
      CMN_systemPrintf("Blink & Temp: %d.%d C\r\n", (temp / 10), abs(temp % 10));
  }
  __delay_ms(500);
}

/**
 * @brief make the pic sleep until next interrupt
 */
static void AppManager_modeSleep(void)
{
  CMN_systemPrintf("State: SLEEP (Press Btn to Wake)\r\n");
  SLEEP();
  NOP();
  __delay_ms(100);
}

/**********************************************************************************************************************/
/* PUBLIC FUNCTION DEFINITIONS                                                                                        */
/**********************************************************************************************************************/
void AppManager_btnAppCallBack(void)
{
  buttonClicked = true;
  uint8_t myMsg[] = "Hello World";
  SERP_enuSendMessage(SERP_ID_TX_CUSTOM_MSG, myMsg, 11); 
}

AppManager_status AppManager_init(void){
    AppManager_status ret =  AppManager_eSTATUS_OK;
    GPIO_status status; 
    status = GPIO_registerBtnCallback(AppManager_btnAppCallBack);
    if (status != GPIO_OK)
    {
        ret = AppManager_eSTATUS_ptrERROR;
    }
    return ret;
}

AppManager_status AppManager_run(void)
{
  currentState = AppManager_APPSTATUS_NORMAL;
  CMN_systemPrintf("--- SYSTEM START ---\r\n");
  
  while (true)
  {
    if (buttonClicked)
    {
      buttonClicked = false;
      currentState++;
      if (currentState > AppManager_APPSTATUS_SLEEP)
      {
        currentState = AppManager_APPSTATUS_NORMAL;
      }
    }    
        
    switch (currentState)
    {
      case AppManager_APPSTATUS_INIT:
        currentState = AppManager_APPSTATUS_NORMAL;
        break;
      case AppManager_APPSTATUS_NORMAL:
        AppManager_modeNormal();
        break;
      case AppManager_APPSTATUS_BLINK:
        AppManager_modeBlink();
        break;
      case AppManager_APPSTATUS_TEMPERATURE:
        AppManager_modeTemperature();
        break;
      case AppManager_APPSTATUS_BLINKTEMP:
        AppManager_modeBlinkTemp();
        break;
      case AppManager_APPSTATUS_SLEEP:
        AppManager_modeSleep();
        break;
      default:
        currentState = AppManager_APPSTATUS_NORMAL;
        break;
    }
  }
  return AppManager_unexpected_end;
}