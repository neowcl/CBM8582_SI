/**
* @file        cbm8582m_system.c
* @brief       This file provides all the basic SYSTEM firmware functions.
* @author      ChipSea MCU Group
* @version     1.0.0
* @date        2024.09.11
* @copyright   CHIPSEA TECHNOLOGIES (SHENZHEN) CORP.
* @note        
****************************************************************************************************
* @par Modify record:
* <tr><th>Date          <th>Version    <th>Author     <th>Description
* <tr><td>2024.09.11    <td>1.0.0      <td>ChipSea    <td>
* -# 
* </table>
*
****************************************************************************************************
*/


/***************************************************************************************************
 * @includes
***************************************************************************************************/
#include "cbm8582m_system.h"
#include "cbm8582m_rcu.h"
#include "cbm8582m_flash.h"

/***************************************************************************************************
 * @definitions
***************************************************************************************************/

/** @addtogroup CBM8582M_StdPeriph_Driver
  * @{
  */

/** @defgroup SYSTEM SYSTEM
  * @brief    SYSTEM driver modules
  * @{
  */

///@cond

/***************************************************************************************************
 * @variables
***************************************************************************************************/

uint32_t SystemCoreClock         = HRC_VALUE_16M;                     /*!< System Clock Frequency Default(Core Clock) */


/***************************************************************************************************
 * @functions
***************************************************************************************************/

/**
  * @brief  Setup the microcontroller system
  *         Initialize the Embedded Flash Interface, the PLL and update the
  *         SystemCoreClock variable.
  * @note   This function should be used only after reset.
  * @param  None
  * @retval None
  */
void systeminit (void)
{
   flash_wait_counter_set(FMC_WCR_WCNT_0);
   rcu_hrc_clock_set(RCU_CTR_HRC_16M);	
   rcu_hclk_config(RCU_HCLK_CFG_SYSCLK_DIV1);
   rcu_pclk_config(RCU_PCLK_CFG_HCLK_DIV1);
}

///@endcond

/**
  * @}
  */

/**
  * @}
  */
