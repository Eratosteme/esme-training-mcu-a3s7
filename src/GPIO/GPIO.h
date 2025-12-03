/* 
 * *****************************************************************************
 * Company: ESME Sudria
 * Projet: Projet ESME
 * 
 * *****************************************************************************
 * @file:     GPIO.h
 * 
 * @author:   Ephistos
 * @date      31 octobre 2025, 03:02
 * @version   0.0.0
 * @copyright Copyright (c) 2025 This software is used for education proposal
 */

#ifndef GPIO_H
#define	GPIO_H

#ifdef	__cplusplus
extern "C" {
#endif

/**********************************************************************************************************************/
/* INCLUDE FILES                                                                                                      */
/**********************************************************************************************************************/

    
 
/**********************************************************************************************************************/
/* CONSTANTS, MACROS                                                                                                  */
/**********************************************************************************************************************/
#define GPIO_MA_MACRO
    
/**********************************************************************************************************************/
/* TYPES                                                                                                              */
/**********************************************************************************************************************/
/**
 * @brief Enumeration used to list return status of the function in GPIO module
*/
typedef enum GPIO_status
{
  GPIO_OK = 0, // Tous va bien
  GPIO_NOT_OK, // Erreur?
  GPIO_UNDEFINED,
  GPIO_CALLBACK_INIT_ERROR,
  GPIO_CALLBACK_REGISTER_ERROR,
}GPIO_status;

/*--------------------------------------------------------------------------------------------------------------------*/
/**
 * @brief Placeholder type for the callback
*/
typedef void (*GPIO_btnAppCallBackType)(void);

/**********************************************************************************************************************/
/* PUBLIC FUNCTION PROTOTYPES                                                                                         */
/**********************************************************************************************************************/
/*--------------------------------------------------------------------------------------------------------------------*/
/**
 * @brief function to initialize the GPIO Module
 * @return Return GPIO_status GPIO_OK if execution is successful
 */
GPIO_status GPIO_initialize(void);

/*--------------------------------------------------------------------------------------------------------------------*/
/**
 * @brief function to set the led pin HIGH
 * @return Return GPIO_status GPIO_OK if execution is successful
 */
GPIO_status GPIO_setGpioHigh(void);

/*--------------------------------------------------------------------------------------------------------------------*/
/**
 * @brief function to set the led pin LOW
 * @return Return GPIO_status GPIO_OK if execution is successful
 */
GPIO_status GPIO_setGpioLow(void);

/*--------------------------------------------------------------------------------------------------------------------*/
/**
 * @brief function register the callback of the button
 * @return Return GPIO_status GPIO_OK if execution is successful
 */
GPIO_status GPIO_registerBtnCallback(GPIO_btnAppCallBackType callback);

#ifdef	__cplusplus
}
#endif

#endif	/* GPIO_H */

