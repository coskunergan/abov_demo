; /**
; *******************************************************************************
; * @file          UL60730_register_keil.s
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


		AREA		UL60730_REGS_CHK, CODE, READONLY

		GLOBAL 		UL60730_register_post
		GLOBAL 		UL60730_register_bist 

;;====================================================================
;;
;; @ Function : UL60730_register_post
;;
;; @ Return
;;			UL60730_
;;
;; @ Remarks
;;			purpose : conduct the "stuck at" test of CPU registers R0-14
;;			location : at initialization
;; 
;;
;;
;;====================================================================

REG_AA       DCD     0xAAAAAAAA
REG_55       DCD     0x55555555
REG_80       DCD     0x80000000
REG_A8       DCD     0xAAAAAAA8
REG_54       DCD     0x55555554
REG_50       DCD     0x00000000	  
REG_01       DCD     0x00000001
REG_00       DCD     0x00000000

UL60730_register_post

        PUSH {R4-R7, LR}  
         
		;--------------------------------------------------------------------------------
		;flag
		;--------------------------------------------------------------------------------		
		MOVS    R0, #0x00 
		UXTB 	R0, R0
		ADDS 	R0, #0				 				    ; Set Z(ero) Flag
		BNE 	UL60730_register_init_ERROR1            ; Fails if Z clear 
		BMI 	UL60730_register_init_ERROR1            ; Fails if N is set (Result minus or negative)
		SUBS 	R0, #1               				    ; Set N(egative) Flag
		BPL 	UL60730_register_init_ERROR1            ; Fails if N clear <Result positive or zero plus
		ADDS 	R0, #2                				    ; Set C(arry) Flag and  do not set Z
		BCC 	UL60730_register_init_ERROR1            ; Fails if C clear > Arithmetic operation did not give carry-out
		BEQ 	UL60730_register_init_ERROR1            ; Fails if Z is set
		BMI 	UL60730_register_init_ERROR1            ; Fails if N is set >   Minus
        
		LDR     R0, =REG_80      	  	                ; Prepares Overflow test
		LDR     R0, [R0]
		ADDS    R0, R0, R0                              ; Set V(overflow) Flag
		BVC     UL60730_register_init_ERROR1            ; Fails if V clear
	
		;--------------------------------------------------------------------------------
		; R1
		;--------------------------------------------------------------------------------	
		LDR     R0, =REG_AA
		LDR     R1, [R0]
		LDR     R0, [R0]
		CMP     R0, R1
		BNE     UL60730_register_init_ERROR1
		LDR     R0, =REG_55
		LDR     R1, [R0]
		LDR     R0, [R0]
		CMP     R0, R1
		BNE     UL60730_register_init_ERROR1

		;--------------------------------------------------------------------------------
		; R2
		;--------------------------------------------------------------------------------		
		LDR     R0, =REG_AA
		LDR     R2, [R0]
		LDR     R0, [R0]
		CMP     R0, R2
		BNE     UL60730_register_init_ERROR1
		LDR     R0, =REG_55
		LDR     R2, [R0]
		LDR     R0, [R0]
		CMP     R0, R2
        BNE     UL60730_register_init_ERROR1
		
		;--------------------------------------------------------------------------------
		; R3
		;--------------------------------------------------------------------------------
		LDR     R0, =REG_AA
		LDR     R3, [R0]
		LDR     R0, [R0]
		CMP     R0, R3
		BNE     UL60730_register_init_ERROR1
		LDR     R0, =REG_55
		LDR     R3, [R0]
		LDR     R0, [R0]
		CMP     R0, R3
        BNE     UL60730_register_init_ERROR1

		;--------------------------------------------------------------------------------
		; R4
		;--------------------------------------------------------------------------------	
		LDR     R0, =REG_AA
		LDR     R4, [R0]
		LDR     R0, [R0]
		CMP     R0, R4
		BNE     UL60730_register_init_ERROR1
		LDR     R0, =REG_55
		LDR     R4, [R0]
		LDR     R0, [R0]
		CMP     R0, R4
		BNE     UL60730_register_init_ERROR1

		;--------------------------------------------------------------------------------
		; R5
		;--------------------------------------------------------------------------------	
		LDR     R0, =REG_AA
		LDR     R5, [R0]
		LDR     R0, [R0]
		CMP     R0, R5
		BNE     UL60730_register_init_ERROR1
		LDR     R0, =REG_55
		LDR     R5, [R0]
		LDR     R0, [R0]
		CMP     R0, R5
		BNE     UL60730_register_init_ERROR1

		;--------------------------------------------------------------------------------
		; R6
		;--------------------------------------------------------------------------------		
		LDR     R0, =REG_AA
		LDR     R6, [R0]
		LDR     R0, [R0]
		CMP     R0, R6
		BNE     UL60730_register_init_ERROR1
		LDR     R0, =REG_55
		LDR     R6, [R0]
		LDR     R0, [R0]
		CMP     R0, R6
		BNE     UL60730_register_init_ERROR1
            
		;--------------------------------------------------------------------------------
		; R7
		;--------------------------------------------------------------------------------	
		LDR     R0, =REG_AA
		LDR     R7, [R0]
		LDR     R0, [R0]
		CMP     R0, R7
		BNE     UL60730_register_init_ERROR1
		LDR     R0, =REG_55
		LDR     R7, [R0]
		LDR     R0, [R0]
		CMP     R0, R7
		BNE     UL60730_register_init_ERROR1
		
		BAL		UL60730__register_init_OK

UL60730_register_init_ERROR1 
		BAL		UL60730_register_init_ERROR

		;--------------------------------------------------------------------------------
		; R8
		;--------------------------------------------------------------------------------
UL60730__register_init_OK				
        MOV     R1, R8
		LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R8, R0
		CMP     R0, R8
        MOV     R8, R1
		BNE     UL60730_register_init_ERROR2

        MOV     R1, R8
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R8, R0
		CMP     R0, R8
		MOV     R8, R1
		BNE     UL60730_register_init_ERROR2
		 
		;--------------------------------------------------------------------------------
		; R9
		;--------------------------------------------------------------------------------
        MOV     R1, R9
		LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R9, R0
		CMP     R0, R9
        MOV     R9, R1
		BNE     UL60730_register_init_ERROR2

        MOV     R1, R9
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R9, R0
		CMP     R0, R9
        MOV     R9, R1
		BNE     UL60730_register_init_ERROR2

		;--------------------------------------------------------------------------------
		; R10
		;--------------------------------------------------------------------------------
        MOV     R1, R10
        LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R10, R0
		CMP     R0, R10
        MOV     R10, R1
		BNE     UL60730_register_init_ERROR2

        MOV     R1, R10
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R10, R0
		CMP     R0, R10
        MOV     R10, R1
		BNE     UL60730_register_init_ERROR2
		
		;--------------------------------------------------------------------------------
		; R11
		;--------------------------------------------------------------------------------
        MOV     R1, R11
		LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R11, R0
		CMP     R0, R11
        MOV     R11, R1
		BNE     UL60730_register_init_ERROR2

        MOV     R1, R11
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R11, R0
		CMP     R0, R11
        MOV     R11, R1
		BNE     UL60730_register_init_ERROR2


		;--------------------------------------------------------------------------------
		; R12
		;--------------------------------------------------------------------------------	
        MOV     R1, R12
		LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R12, R0
		CMP     R0, R12
        MOV     R12, R1
		BNE     UL60730_register_init_ERROR2

        MOV     R1, R12
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R12, R0
		CMP     R0, R12
        MOV     R12, R1
		BNE     UL60730_register_init_ERROR2

		BAL		UL60730__register_init_OK2

UL60730_register_init_ERROR2 
		BAL		UL60730_register_init_ERROR

		;--------------------------------------------------------------------------------
		; R14 :: LR (Link Register)
		;--------------------------------------------------------------------------------
UL60730__register_init_OK2
        MOV     R1, R14        
        LDR     R0, =REG_AA
		LDR     R0, [R0]
        MOV     R14, R0
		CMP     R0, R14
        MOV     R14, R1
		BNE	    UL60730_register_init_ERROR

        MOV     R1, R14        
        LDR     R0, =REG_55
		LDR     R0, [R0]
        MOV     R14, R0
		CMP     R0, R14
        MOV     R14, R1
		BNE	    UL60730_register_init_ERROR			

        ;--------------------------------------------------------------------------------
		; PRIMASK
		;--------------------------------------------------------------------------------		
		MRS		R0, PRIMASK			                  
		LDR 	R1, =REG_00
        LDR 	R1, [R1]
    	MSR 	PRIMASK, R1  
	    MRS 	R2, PRIMASK
    	CMP 	R2, R1  
    	MSR		PRIMASK, R0
    	BNE 	UL60730_register_init_ERROR	

		MRS		R0, PRIMASK			                  
		LDR 	R1, =REG_01
        LDR 	R1, [R1]
    	MSR 	PRIMASK, R1  
    	MRS 	R2, PRIMASK
    	CMP 	R2, R1
    	MSR		PRIMASK, R0
    	BNE 	UL60730_register_init_ERROR	
        	
		;--------------------------------------------------------------------------------
		; R13 :: Stack pointer (Register R13)
		;--------------------------------------------------------------------------------		
		MRS     R0, PSP                                 ; Save process stack value
		LDR     R1, =REG_A8                             ; Test is different (PSP is word aligned, 2 LSB cleared)
		LDR     R1, [R1]
		MSR     PSP, R1                                 ; load process stack value
		MRS     R2, PSP                                 ; Get back process stack value
		CMP     R2, R1                                  ; Verify value
		MSR     PSP, R0                                 ; Restore process stack value
		BNE     UL60730_register_init_ERROR

		MRS     R0, PSP                                 ; Save process stack value
		LDR     R1, =REG_54                             ; Test is different (PSP is word aligned, 2 LSB cleared)
		LDR     R1, [R1]
		MSR     PSP, R1                                  ; load process stack value
		MRS     R2, PSP                                  ; Get back process stack value
		CMP     R2, R1                                   ; Verify value
		MSR     PSP, R0                                 ; Restore process stack value
		BNE     UL60730_register_init_ERROR

		; Stack pointer (Register R13)
		MRS     R0, MSP                                 ; Save stack pointer value
		LDR     R1, =REG_A8                             ; Test is different (SP is word aligned, 2 LSB cleared)
		LDR     R1, [R1]
		MSR     MSP, R1			                        ; load SP value
		MRS     R2, MSP			                        ; Get back SP value
		CMP     R2, R1			                        ; Verify value
		MSR     MSP, R0			                        ; Restore stack pointer value		
		BNE     UL60730_register_init_ERROR
		
		MRS     R0, MSP                                 ; Save stack pointer value
		LDR     R1, =REG_54
		LDR     R1, [R1]			                    ; load SP value
		MSR     MSP, R1			                        ; Get back SP value
		MRS     R2, MSP			                        ; Verify value
		CMP     R2, R1
		MSR     MSP, R0			                        ; Restore stack pointer value		
		BNE     UL60730_register_init_ERROR
		
		BAL		UL60730_register_init_ret
		
UL60730_register_init_ERROR	
		MOVS    R0, #0x3                                ; UL60730_REGISTER_POST_FAIL  ((uint32_t)3)
		POP		{R4-R7, PC}
		
		NOP		

		BX		LR
		
UL60730_register_init_ret
		MOVS    R0, #0x2                                ; UL60730_REGISTER_POST_OK    ((uint32_t)2)
		POP		{R4-R7, PC}
 		
		NOP 
      
        BX		LR

;;====================================================================
;;
;; @ Function : UL60730_register_bist
;;
;; @ Return
;;			UL60730_
;;
;; @ Remarks
;;			purpose : conduct the "stuck at" test of CPU registers R0-14
;;			location : at run
;; 
;;
;;
;;====================================================================
UL60730_register_bist                                   ; FUNCTION
		
		PUSH 		{R4-R7, LR}
        	
		;--------------------------------------------------------------------------------
		; R1
		;;--------------------------------------------------------------------------------
		LDR     R0, =REG_AA
		LDR     R1, [R0]
		LDR     R0, [R0]
		CMP     R0, R1
		BNE     UL60730_register_run_ERROR1
		LDR     R0, =REG_55
		LDR     R1, [R0]
		LDR     R0, [R0]
		CMP     R0, R1
		BNE     UL60730_register_run_ERROR1

		;--------------------------------------------------------------------------------
		; R2
		;--------------------------------------------------------------------------------	
		LDR     R0, =REG_AA
		LDR     R2, [R0]
		LDR     R0, [R0]
		CMP     R0, R2
		BNE     UL60730_register_run_ERROR1
		LDR     R0, =REG_55
		LDR     R2, [R0]
		LDR     R0, [R0]
		CMP     R0, R2
		BNE     UL60730_register_run_ERROR1

		;--------------------------------------------------------------------------------
		; R3
		;--------------------------------------------------------------------------------
		LDR     R0, =REG_AA
		LDR     R3, [R0]
		LDR     R0, [R0]
		CMP     R0, R3
		BNE     UL60730_register_run_ERROR1
		LDR     R0, =REG_55
		LDR     R3, [R0]
		LDR     R0, [R0]
		CMP     R0, R3
		BNE     UL60730_register_run_ERROR1

		;--------------------------------------------------------------------------------
		; R4
		;--------------------------------------------------------------------------------
		LDR     R0, =REG_AA
		LDR     R4, [R0]
		LDR     R0, [R0]
		CMP     R0, R4
		BNE     UL60730_register_run_ERROR1
		LDR     R0, =REG_55
		LDR     R4, [R0]
		LDR     R0, [R0]
		CMP     R0, R4
		BNE     UL60730_register_run_ERROR1
 
		;--------------------------------------------------------------------------------
		; R5
		;--------------------------------------------------------------------------------	
		LDR     R0, =REG_AA
		LDR     R5, [R0]
		LDR     R0, [R0]
		CMP     R0, R5
		BNE     UL60730_register_run_ERROR1
		LDR     R0, =REG_55
		LDR     R5, [R0]
		LDR     R0, [R0]
		CMP     R0, R5
		BNE     UL60730_register_run_ERROR1

		;--------------------------------------------------------------------------------
		; R6
		;--------------------------------------------------------------------------------		
		LDR     R0, =REG_AA
		LDR     R6, [R0]
		LDR     R0, [R0]
		CMP     R0, R6
		BNE     UL60730_register_run_ERROR1
		LDR     R0, =REG_55
		LDR     R6, [R0]
		LDR     R0, [R0]
		CMP     R0, R6
		BNE     UL60730_register_run_ERROR1

		;--------------------------------------------------------------------------------
		; R7
		;--------------------------------------------------------------------------------	
		LDR     R0, =REG_AA
		LDR     R7, [R0]
		LDR     R0, [R0]
		CMP     R0, R7
		BNE     UL60730_register_run_ERROR1
		LDR     R0, =REG_55
		LDR     R7, [R0]
		LDR     R0, [R0]
		CMP     R0, R7
		BNE     UL60730_register_run_ERROR1

		BAL		UL60730__register_run_OK

UL60730_register_run_ERROR1 
		BAL		UL60730_register_run_ERROR

		;--------------------------------------------------------------------------------
		; R8
		;--------------------------------------------------------------------------------
UL60730__register_run_OK				
        MOV     R1, R8
		LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R8, R0
		CMP     R0, R8
        MOV     R8, R1
		BNE     UL60730_register_run_ERROR

        MOV     R1, R8
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R8, R0
		CMP     R0, R8
        MOV     R8, R1
		BNE     UL60730_register_run_ERROR
			
		;--------------------------------------------------------------------------------
		; R9
		;--------------------------------------------------------------------------------	
        MOV     R1, R9
		LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R9, R0
		CMP     R0, R9
        MOV     R9, R1
		BNE     UL60730_register_run_ERROR

        MOV     R1, R9
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R9, R0
		CMP     R0, R9
        MOV     R9, R1
		BNE     UL60730_register_run_ERROR

		;--------------------------------------------------------------------------------
		; R10
		;--------------------------------------------------------------------------------	
        MOV     R1, R10
		LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R10, R0
		CMP     R0, R10
        MOV     R10, R1
		BNE     UL60730_register_run_ERROR

        MOV     R1, R10
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R10, R0
		CMP     R0, R10
        MOV     R10, R1
		BNE     UL60730_register_run_ERROR
		
		;--------------------------------------------------------------------------------
		; R11
		;--------------------------------------------------------------------------------	
        MOV     R1, R11
		LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R11, R0
		CMP     R0, R11
        MOV     R11, R1
		BNE     UL60730_register_run_ERROR

        MOV     R1, R11
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R11, R0
		CMP     R0, R11
        MOV     R11, R1
		BNE     UL60730_register_run_ERROR

		;--------------------------------------------------------------------------------
		; R12
		;--------------------------------------------------------------------------------	
        MOV     R1, R12
		LDR     R0, =REG_AA
		LDR     R0, [R0]
		MOV     R12, R0
		CMP     R0, R12
        MOV     R12, R1
		BNE     UL60730_register_run_ERROR

        MOV     R1, R12
		LDR     R0, =REG_55
		LDR     R0, [R0]
		MOV     R12, R0
		CMP     R0, R12
        MOV     R12, R1
		BNE     UL60730_register_run_ERROR

		;--------------------------------------------------------------------------------
		; R14 :: LR (Link Register)
		;--------------------------------------------------------------------------------
        MOV     R1, R14        
        LDR     R0, =REG_AA
		LDR     R0, [R0]
        MOV     R14, R0
		CMP     R0, R14
        MOV     R14, R1        
		BNE	    UL60730_register_run_ERROR

        MOV     R1, R14        
        LDR     R0, =REG_55
		LDR     R0, [R0]
        MOV     R14, R0
		CMP     R0, R14
        MOV     R14, R1        
		BNE	    UL60730_register_run_ERROR			
		BAL	    UL60730_register_run_ret
		
UL60730_register_run_ERROR	
		MOVS    R0, #0x5                   ; UL60730_REGISTER_BIST_FAIL   ((uint32_t)5)
		POP     {R4-R7, PC}
		NOP

		BX		LR

UL60730_register_run_ret 
		MOVS    R0, #0x4                   ; UL60730_REGISTER_BIST_OK     ((uint32_t)4)
		POP	    {R4-R7, PC} 
 		
		NOP 
		NOP 
		BX		LR
		
		END
			
		

