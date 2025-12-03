/**
 ***********************************************************************************************************************
 * Company: Esme Sudria
 * Project: Projet Esme
 *
 ***********************************************************************************************************************
 * @file      MCP9700.h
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

#ifndef MCP9700_H
#define	MCP9700_H

/**********************************************************************************************************************/
/* INCLUDE FILES                                                                                                      */
/**********************************************************************************************************************/

#include <stdint.h>

#ifdef	__cplusplus
extern "C" {
#endif

/**********************************************************************************************************************/
/* CONSTANTS, MACROS                                                                                                  */
/**********************************************************************************************************************/
/**
 * @brief voltage band available for the sensor (5000-2600)
 */
#define MCP9700_VREF_MV         3300U   

/**
 * @brief resolution of the ADC
 */
#define MCP9700_ADC_RESOLUTION  1024U   

/**
 * @brief resolution of the ADC
 */
#define MCP9700_OFFSET_MV       500U    // 500mV à 0°C
    
/**
 * @brief error 
 */
#define MCP9700_ERROR       -9999    // 500mV à 0°C

/**********************************************************************************************************************/
/* PUBLIC FUNCTION PROTOTYPES                                                                                         */
/**********************************************************************************************************************/
/**
 * @brief initialize the MCP9700 module
 */
void MCP9700_Init(void);

/**
 * @brief Lit la température et retourne des dixièmes de degrés.
 * @return Ex: 235 pour 23.5°C. Retourne -9999 en cas d'erreur.
 */
int16_t MCP9700_GetDeciCelsius(void);

#ifdef	__cplusplus
}
#endif

#endif	/* MCP9700_H */