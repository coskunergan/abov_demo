; /**
; *******************************************************************************
; * @file           UL60730_ram_keil.s
; * @author         ABOV R&D Division
; * @brief          UL60730 Library
; *
; * Copyright 2023 ABOV Semiconductor Co.,Ltd. All rights reserved.
; *
; * This file is licensed under terms that are found in the LICENSE file
; * located at Document directory.
; * If this file is delivered or shared without applicable license terms,
; * the terms of the BSD-3-Clause license shall be applied.
; * Reference: https://opensource.org/licenses/BSD-3-Clause
; ******************************************************************************/


		AREA 		UL60730_RAMCHECK, CODE, READONLY

		GLOBAL 		UL60730_ram_marchC_check			


;===============================================================================
; @ Name : uint32_t UL60730_ram_marchC_check (uint32_t addr) 
;
; @ Parameter 
;		addr			address under test
;
; @ Return
;		0 			PASS
;		non-zero 	FAIL 
;===============================================================================
; Register Usage 
;
;		R0			pointer to the target address
;					final holder of the return-value 
;
;		R1			contains the bit position under test 
; 
;		R2			return value (0=success, non-zero=fail) 
;					temporary holder of the return-value 
;
;		R3			contains the data to compare 
;
;		R4			contain the value read from SRAM 
;		R5			count (i=0 .. 31,   31 .. 0) 
; 
;		R6			save the original value of the target RAM 
;					temp 
;		R7			save the original value of PRIMASK 
;
;===============================================================================

BIT_80       DCD     0x80000000

UL60730_ram_marchC_check

	PUSH		{R4-R7, LR} 
		
	;----------------------------------------------------------------------
	; GLOBAL INTERRUPT DISABLE 
	;----------------------------------------------------------------------
	MRS			R7, PRIMASK					; save the original value to R7
	MOVS		R6, #1
	MSR			PRIMASK, R6	

	;----------------------------------------------------------------------
	; data backup 
	;----------------------------------------------------------------------
	LDR			R6, [R0, #0x00]				; save the original value of the target RAM to R6

	;----------------------------------------------------------------------
	; error = 0
	;----------------------------------------------------------------------
	MOVS		R2, #0						; initialize the return value 
	
	;----------------------------------------------------------------------
	; bitpos = 0x0000_0001 
	;----------------------------------------------------------------------
	MOVS		R1, #0x01 					; bitpos = 0x0000_0001 

	;----------------------------------------------------------------------
	; initial test for value of zero 
	; 
	;----------------------------------------------------------------------
	MOVS		R3, #0						; compare_data = 0
	
	STR			R3, [R0, #0]				; *p_addr = 0 
	LDR			R4, [R0, #0]				; temp = *p_addr 
	
	CMP			R3, R4						; if (temp == compare) ? 
	BEQ			UL60730_RAM_Check_0To1
	
	MOVS			R2, #1					; if not, error = 0xFFFFFFFF
    B           UL60730_RAM_Check_NG


;;--------------------------------------------------------------------------------
;; These codes are located here for the range issue 
;;--------------------------------------------------------------------------------
UL60730_RAM_Check_NG
	MOVS		R2, #1
	B 		UL60730_RAM_Check_ret
		
	;=======================================================
	; test 0 --> 1 
	;=======================================================
UL60730_RAM_Check_0To1
	MOVS		R5, #0						; count = 0
    LDR			R4, [R0, #0]				; temp = *p_addr 
	CMP			R3, R4						; if (temp == compare) ? 
	BNE			UL60730_RAM_Check_NG
	B			UL60730_RAM_Check_0To1_check_count 

UL60730_RAM_Check_0To1_1
	LDR			R4, [R0, #0]				; temp = *p_addr 
    CMP			R3, R4						; if (temp == compare) ? 
	BNE			UL60730_RAM_Check_NG
    ORRS			R3, R3, R1				; compare_data |= bitpos 
	STR			R3, [R0, #0]				; *p_addr = compare_data
	LDR			R4, [R0, #0]				; data = *p_addr 
	CMP			R3, R4						; if (temp == compare_data) ? 
	BEQ			UL60730_RAM_Check_0To1_2	; success, goto next test 
    ORRS		R2, R2, R1					; error |= bitpos 
    B           UL60730_RAM_Check_NG
	
UL60730_RAM_Check_0To1_2
    LDR			R4, [R0, #0]				; temp = *p_addr 
	CMP			R3, R4						; if (temp == compare) ? 
	BNE			UL60730_RAM_Check_NG
	
	LSLS		R1, R1, #1 					; bitpos <<=1
	ADDS		R5,	R5, #1					; count++

UL60730_RAM_Check_0To1_check_count 	
	LDR			R4, [R0, #0]				; temp = *p_addr 
	CMP			R3, R4						; if (temp == compare) ? 
	BNE			UL60730_RAM_Check_NG
	CMP			R5, #0x20				    ; if (count < 32) ? 
	BLT			UL60730_RAM_Check_0To1_1


	;=======================================================
	; test 1 --> 0 
	;=======================================================
	LDR R5, =BIT_80
	LDR R1,[R5]
	
	MOVS		R5, #0					    ; count = 0

	B			UL60730_RAM_Check_1To0_check_count
	
UL60730_RAM_Check_1TO0_1
	LDR			R4, [R0, #0]				; temp = *p_addr 
    CMP			R3, R4						; if (temp == compare) ? 
	BNE			UL60730_RAM_Check_NG
	
	BICS		R3, R3, R1					; compare_data &= ~bitpos 
	STR			R3, [R0, #0]				; *p_addr = compare_data 
	LDR			R4, [R0, #0]				; temp = *p_addr 

	CMP			R3, R4					    ; if (temp == compare_data) ? 
	BEQ 		UL60730_RAM_Check_1To0_2
    ORRS		R2, R2, R1 				    ; error |= bitpos 
	B           UL60730_RAM_Check_NG
			
UL60730_RAM_Check_1To0_2
    LDR			R4, [R0, #0]				; temp = *p_addr 
	CMP			R3, R4						; if (temp == compare) ? 
	BNE			UL60730_RAM_Check_NG
	
	LSRS		R1, R1, #1 				    ; bitpos >>= 1
	ADDS		R5, R5, #1 				    ; count++
		
UL60730_RAM_Check_1To0_check_count
	LDR			R4, [R0, #0]				; temp = *p_addr 
	CMP			R3, R4						; if (temp == compare) ? 
	BNE			UL60730_RAM_Check_NG
	
	CMP			R5, #0x20				    ; if (count < 32) ?
	BLT			UL60730_RAM_Check_1TO0_1

UL60730_RAM_Check_ret
	
	;----------------------------------------------------------------------
	; restore data 
	;----------------------------------------------------------------------
	STR			R6, [R0, #0x00]				; *p_addr = backup 

	;----------------------------------------------------------------------
	; set return-value 
	;----------------------------------------------------------------------
	MOV			R0, R2					;; return value <-- result 
	
	;----------------------------------------------------------------------
	; GLOBAL INTERRUPT ENABLE  
	;----------------------------------------------------------------------
	MSR			PRIMASK, R7
	
	POP			{R4-R7, PC} 
		

	END
		
