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

#ifndef APPMANAGER_H
#define	APPMANAGER_H

/**********************************************************************************************************************/
/* INCLUDE FILES                                                                                                      */
/**********************************************************************************************************************/
#include <stdbool.h>
#include <stdint.h>

#ifdef	__cplusplus
extern "C" {
#endif

/**********************************************************************************************************************/
/* TYPES                                                                                                              */
/**********************************************************************************************************************/
/**
 * @brief Enumeration used to list return status of AppManager module
*/
typedef enum AppManager_status
{
  AppManager_eSTATUS_OK = 0,
  AppManager_eSTATUS_NOK,
  AppManager_eSTATUS_ptrERROR,
  AppManager_unexpected_end,
} AppManager_status; 
    
/*--------------------------------------------------------------------------------------------------------------------*/
/**
 * @brief Enumeration used to list the possible state of the application
*/
typedef enum AppManager_appState
{
  AppManager_APPSTATUS_INIT = 0,
  AppManager_APPSTATUS_NORMAL,
  AppManager_APPSTATUS_BLINK,
  AppManager_APPSTATUS_TEMPERATURE, // Mode affichage temp
  AppManager_APPSTATUS_BLINKTEMP,   // Mode affichage temp + blink
  AppManager_APPSTATUS_SLEEP,
  AppManager_APPSTATUS_BTNINTERRUPT,
  AppManager_APPSTATUS_ERROR
} AppManager_appState;

/**********************************************************************************************************************/
/* PUBLIC FUNCTION PROTOTYPES                                                                                         */
/**********************************************************************************************************************/
/**
 * @brief Function used to register the callback function for the button
 */
void AppManager_btnAppCallBack(void);

/*--------------------------------------------------------------------------------------------------------------------*/
/**
 * @brief infinite Application loop, should never return
 * @return Return AppManager_status AppManager_unexpected_end 
 */
AppManager_status AppManager_run(void);

/*--------------------------------------------------------------------------------------------------------------------*/
/**
 * @brief function to initialize the the appManager
 * @return Return AppManager_eSTATUS_ptrERROR if there is an error
 * with the callback, AppManager_eSTATUS_OK otherwise 
 */
AppManager_status AppManager_init(void);

#ifdef	__cplusplus
}
#endif

#endif	/* APPMANAGER_H */