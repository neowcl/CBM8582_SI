;*******************************************************************************
;* File Name          : startup_cbm8582m.S
;* Description        : CBM858xM devices vector table for MDK-ARM toolchain.
;*                      This module performs:
;*                      - Set the initial SP
;*                      - Set the initial PC == Reset_Handler
;*                      - Set the vector table entries with the exceptions ISR address
;*                      - Configure the system clock
;*                      - Branches to __main in the C library (which eventually
;*                        calls main()).
;*                      After Reset the CortexM0 processor is in Thread mode,
;*                      priority is Privileged, and the Stack is set to Main.
;* Author			  : ChipSea MCU Group
;* Version			  : V1.0.0
;* Date 			  : 06-22-2022.
;* copyright          : CHIPSEA TECHNOLOGIES (SHENZHEN) CORP.
;* note 
;      Licensed under MCD-CS Liberty SW License Agreement V1, (the "License");
;      You may not use this file except in compliance with the License.
;      You may obtain a copy of the License at:
;
;		  http://www.chipsea.com/software_license_agreement_liberty_v1
;
;    Unless required by applicable law or agreed to in writing, software 
;    distributed under the License is distributed on an "AS IS" BASIS, 
;    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
;    See the License for the specific language governing permissions and
;    limitations under the License.
;*******************************************************************************
;
; <h> Stack Configuration
;   <o> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Stack_Size      EQU     0x00001000

                AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size
__initial_sp


; <h> Heap Configuration
;   <o>  Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Heap_Size       EQU     0x00000200

                AREA    HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit

                PRESERVE8
                THUMB


; Vector Table Mapped to Address 0 at Reset
                AREA    RESET, DATA, READONLY
                EXPORT  __Vectors
                EXPORT  __Vectors_End
                EXPORT  __Vectors_Size

__Vectors       DCD     __initial_sp                   ; Top of Stack
                DCD     Reset_Handler                  ; Reset Handler
                DCD     NMI_Handler                    ; NMI Handler
                DCD     HardFault_Handler              ; Hard Fault Handler
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     SVC_Handler                    ; SVCall Handler
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     PendSV_Handler                 ; PendSV Handler
                DCD     SysTick_Handler                ; SysTick Handler

                ; External Interrupts
                DCD     WWDT_IRQHandler                ; Window Watchdog
                DCD     0                              ; 
                DCD     0                              ; 
                DCD     FLASH_IRQHandler               ; FLASH
                DCD     RCU_IRQHandler                 ; RCU
                DCD     EXTI0_1_IRQHandler             ; EXTI Line 0 and 1
                DCD     EXTI2_3_IRQHandler             ; EXTI Line 2 and 3
                DCD     EXTI4_15_IRQHandler            ; EXTI Line 4 to 15
                DCD     0                 	       ; Reserved
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     0                	       ; Reserved 
                DCD     0                              ; Reserved
                DCD     0                              ; Reserved
                DCD     0                 	       ; Reserved
                DCD     ECC_1BIT_IRQHandler            ; ECC_1BIT_IRQHandler
                DCD     LPTIM_IRQHandler               ; LPTIM Handler
                DCD     ECC_MORE_1BITS_IRQHandler      ; ECC_MORE_1BITS_IRQHandler
                DCD     TIM14_IRQHandler               ; TIM14 Handler
                DCD     HASH1_IRQHandler               ; HASH1_IRQHandler
                DCD     HASH256_IRQHandler             ; HASH256_IRQHandler
                DCD     SWC_IRQHandler                 ; SWC_IRQHandler
                DCD     I2C1_IRQHandler                ; I2C1 Handler
                DCD     0                              ; Reserved
                DCD     SPI1_IRQHandler                ; SPI1 Handler
                DCD     0                              ; Reserved
                DCD     USART1_IRQHandler              ; USART1 Handler
                DCD     USART2_IRQHandler              ; USART2 Handler
                DCD     0                              ; Reserved
                
__Vectors_End

__Vectors_Size  EQU  __Vectors_End - __Vectors

                AREA    |.text|, CODE, READONLY

; Reset handler routine
Reset_Handler    PROC
                 EXPORT  Reset_Handler                 [WEAK]
                IMPORT  __main
                IMPORT  systeminit
				LDR     R0, =systeminit
				BLX     R0
				LDR     R0, =__main
				BX      R0
				ENDP

; Dummy Exception Handlers (infinite loops which can be modified)

NMI_Handler     PROC
                EXPORT  NMI_Handler                    [WEAK]
                B       .
                ENDP
HardFault_Handler\
                PROC
                EXPORT  HardFault_Handler              [WEAK]
                B       .
                ENDP
SVC_Handler     PROC
                EXPORT  SVC_Handler                    [WEAK]
                B       .
                ENDP
PendSV_Handler  PROC
                EXPORT  PendSV_Handler                 [WEAK]
                B       .
                ENDP
SysTick_Handler PROC
                EXPORT  SysTick_Handler                [WEAK]
                B       .
                ENDP

Default_Handler PROC

                EXPORT  WWDT_IRQHandler                [WEAK]
                EXPORT  FLASH_IRQHandler               [WEAK]
                EXPORT  RCU_IRQHandler                 [WEAK]
                EXPORT  EXTI0_1_IRQHandler             [WEAK]
                EXPORT  EXTI2_3_IRQHandler             [WEAK]
                EXPORT  EXTI4_15_IRQHandler            [WEAK]
                EXPORT  ECC_1BIT_IRQHandler            [WEAK]
                EXPORT  LPTIM_IRQHandler               [WEAK]
                EXPORT  ECC_MORE_1BITS_IRQHandler      [WEAK]
                EXPORT  TIM14_IRQHandler               [WEAK]
                EXPORT  HASH1_IRQHandler               [WEAK]
                EXPORT  HASH256_IRQHandler             [WEAK]
                EXPORT  SWC_IRQHandler                 [WEAK]
                EXPORT  I2C1_IRQHandler                [WEAK]
                EXPORT  SPI1_IRQHandler                [WEAK]
                EXPORT  USART1_IRQHandler              [WEAK]
                EXPORT  USART2_IRQHandler              [WEAK]


WWDT_IRQHandler          
FLASH_IRQHandler         
RCU_IRQHandler           
EXTI0_1_IRQHandler       
EXTI2_3_IRQHandler       
EXTI4_15_IRQHandler                
ECC_1BIT_IRQHandler      
LPTIM_IRQHandler         
ECC_MORE_1BITS_IRQHandler
TIM14_IRQHandler         
HASH1_IRQHandler         
HASH256_IRQHandler       
SWC_IRQHandler           
I2C1_IRQHandler          
SPI1_IRQHandler          
USART1_IRQHandler        
USART2_IRQHandler        


                B       .

                ENDP

                ALIGN

;*******************************************************************************
; User Stack and Heap initialization
;*******************************************************************************
                 IF      :DEF:__MICROLIB
                
                 EXPORT  __initial_sp
                 EXPORT  __heap_base
                 EXPORT  __heap_limit
                
                 ELSE
                
                 IMPORT  __use_two_region_memory
                 EXPORT  __user_initial_stackheap
                 
__user_initial_stackheap

                 LDR     R0, =  Heap_Mem
                 LDR     R1, =(Stack_Mem + Stack_Size)
                 LDR     R2, = (Heap_Mem +  Heap_Size)
                 LDR     R3, = Stack_Mem
                 BX      LR

                 ALIGN

                 ENDIF

                 END

;************END OF FILE**********





