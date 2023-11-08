; /**
; *******************************************************************************
; * @file           UL60730_register_iar.s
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

    SECTION .text:CODE(2)
 
        PUBLIC     UL60730_register_post
        PUBLIC     UL60730_register_bist
 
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

UL60730_register_post
		
        PUSH {R4-R7, LR}  

		;--------------------------------------------------------------------------------
		;flag
		;;--------------------------------------------------------------------------------			    		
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

		LDR 	R0, =0x80000000     	  			    ; Prepares Overflow test
		ADDS 	R0, R0, R0           					; Set V(overflow) Flag
		BVC 	UL60730_register_init_ERROR1          	; Fails if V clear overflow clear
         			
		;--------------------------------------------------------------------------------
		; R1
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R1, =0xAAAAAAAA
		CMP     R0, R1
		BNE		UL60730_register_init_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R1, =0x55555555
		CMP     R0, R1
		BNE		UL60730_register_init_ERROR1	

		;--------------------------------------------------------------------------------
		; R2
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R2, =0xAAAAAAAA
		CMP     R0, R2
		BNE		UL60730_register_init_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R2, =0x55555555
		CMP     R0, R2
		BNE		UL60730_register_init_ERROR1		

		;--------------------------------------------------------------------------------
		; R3
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R3, =0xAAAAAAAA
		CMP     R0, R3
		BNE		UL60730_register_init_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R3, =0x55555555
		CMP     R0, R3
		BNE		UL60730_register_init_ERROR1	

		;--------------------------------------------------------------------------------
		; R4
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R4, =0xAAAAAAAA
		CMP     R0, R4
		BNE		UL60730_register_init_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R4, =0x55555555
		CMP     R0, R4
		BNE		UL60730_register_init_ERROR1	

		;--------------------------------------------------------------------------------
		; R5
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R5, =0xAAAAAAAA
		CMP     R0, R5
		BNE		UL60730_register_init_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R5, =0x55555555
		CMP     R0, R5
		BNE		UL60730_register_init_ERROR1	

		;--------------------------------------------------------------------------------
		; R6
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R6, =0xAAAAAAAA
		CMP     R0, R6
		BNE		UL60730_register_init_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R6, =0x55555555
		CMP     R0, R6
		BNE		UL60730_register_init_ERROR1		

		;--------------------------------------------------------------------------------
		; R7
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R7, =0xAAAAAAAA
		CMP     R0, R7
		BNE		UL60730_register_init_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R7, =0x55555555
		CMP     R0, R7
		BNE		UL60730_register_init_ERROR1	

		B		UL60730__register_init_OK

UL60730_register_init_ERROR1 
		B			UL60730_register_init_ERROR

		;--------------------------------------------------------------------------------
		; R8
		;--------------------------------------------------------------------------------
UL60730__register_init_OK
        MOV     R1, R8                          ; back up R8 data
        LDR     R0, =0xAAAAAAAA
        MOV     R8, R0
		CMP     R0, R8
        MOV     R8, R1                          ; restore R8 data
		BNE		UL60730_register_init_ERROR2
        
        MOV     R1, R8                          ; back up R8 data
        LDR     R0, =0x55555555
        MOV     R8, R0
		CMP     R0, R8
        MOV     R8, R1                          ; restore R8 data
		BNE		UL60730_register_init_ERROR2		

		;--------------------------------------------------------------------------------
		; R9
		;--------------------------------------------------------------------------------
        MOV     R1, R9                          ; back up R9 data
        LDR     R0, =0xAAAAAAAA
        MOV     R9, R0
		CMP     R0, R9
        MOV     R9, R1                          ; restore R9 data
		BNE		UL60730_register_init_ERROR2
        
        MOV     R1, R9                          ; back up R9 data
        LDR     R0, =0x55555555
        MOV     R9, R0
		CMP     R0, R9
        MOV     R9, R1                          ; restore R9 data
		BNE		UL60730_register_init_ERROR2	


		;--------------------------------------------------------------------------------
		; R10
		;--------------------------------------------------------------------------------
        MOV     R1, R10                          ; back up R10 data
        LDR     R0, =0xAAAAAAAA
        MOV     R10, R0
		CMP     R0, R10
        MOV     R10, R1                          ; restore R10 data
		BNE		UL60730_register_init_ERROR2
        
        MOV     R1, R10                          ; back up R10 data
        LDR     R0, =0x55555555
        MOV     R10, R0
		CMP     R0, R10
        MOV     R10, R1                          ; restore R10 data
		BNE		UL60730_register_init_ERROR2		

		;--------------------------------------------------------------------------------
		; R11
		;--------------------------------------------------------------------------------
        MOV     R1, R11                          ; back up R11 data
        LDR     R0, =0xAAAAAAAA
        MOV     R11, R0
		CMP     R0,R11
        MOV     R11, R1                          ; restore R11 data
		BNE		UL60730_register_init_ERROR2
        
        MOV     R1, R11                          ; back up R11 data
        LDR     R0, =0x55555555
        MOV     R11, R0
		CMP     R0,R11
        MOV     R11, R1                          ; restore R11 data
		BNE		UL60730_register_init_ERROR2	

		;--------------------------------------------------------------------------------
		; R12
		;--------------------------------------------------------------------------------
        MOV     R1, R12                          ; back up R12 data
        LDR     R0, =0xAAAAAAAA
        MOV     R12, R0
		CMP     R0, R12
        MOV     R12, R1                          ; restore R12 data
		BNE		UL60730_register_init_ERROR2
        
        MOV     R1, R12                          ; back up R12 data
        LDR     R0, =0x55555555
        MOV     R12, R0
		CMP     R0, R12
        MOV     R12, R1                          ; restore R12 data
		BNE		UL60730_register_init_ERROR2		

        BAL	    UL60730__register_init_OK2

UL60730_register_init_ERROR2 
		BAL		UL60730_register_init_ERROR
        
		;--------------------------------------------------------------------------------
		; R14
		;--------------------------------------------------------------------------------
UL60730__register_init_OK2
        MOV     R1, R14
        LDR     R0, =0xAAAAAAAA
        MOV     R14, R0
		CMP     R0, R14
        MOV     R14, R1                          ; restore R14 data
		BNE		UL60730_register_init_ERROR
        
        MOV     R1, R14                          ; back up R14 data
        LDR     R0, =0x55555555
        MOV     R14, R0
		CMP     R0, R14
        MOV     R14, R1                          ; restore R14 data
		BNE		UL60730_register_init_ERROR
	   
	    ;--------------------------------------------------------------------------------
		; PRIMASK
		;--------------------------------------------------------------------------------		
		MRS		R0, PRIMASK					            ; back up PRIMASK 
		MOVS	R1, #0
		MSR 	PRIMASK, R1  
		MRS 	R2, PRIMASK
		CMP 	R2, R1
        MSR		PRIMASK, R0                             ; restor PRIMASK
		BNE 	UL60730_register_init_ERROR	
        
        MRS		R0, PRIMASK					            ; back up PRIMASK 
		MOVS	R1, #1
		MSR 	PRIMASK, R1  
		MRS 	R2, PRIMASK
		CMP 	R2, R1
        MSR		PRIMASK, R0                             ; restor PRIMASK
		BNE 	UL60730_register_init_ERROR	
	
		;--------------------------------------------------------------------------------
		; R13 Stack pointer (Register R13)
		;--------------------------------------------------------------------------------
		MRS 	R0, PSP         			            ; Save process stack value
        LDR     R1, =0xAAAAAAA8
		MSR 	PSP, R1         			            ; load process stack value
		MRS 	R2, PSP         			            ; Get back process stack value
		CMP 	R2, R1          			            ; Verify value
        MSR 	PSP, R0         			            ; Restore process stack value
		BNE 	UL60730_register_init_ERROR
        
        MRS 	R0, PSP         			            ; Save process stack value
        LDR     R1, =0x55555554
		MSR 	PSP, R1         			            ; load process stack value
		MRS 	R2, PSP         			            ; Get back process stack value
		CMP 	R2, R1          			            ; Verify value
        MSR 	PSP, R0         			            ; Restore process stack value
		BNE 	UL60730_register_init_ERROR
		
		MRS 	R0, MSP         			            ; Save process stack value
        LDR     R1, =0xAAAAAAA8
		MSR 	MSP, R1         			            ; load process stack value
		MRS 	R2, MSP         			            ; Get back process stack value
		CMP 	R2, R1          			            ; Verify value
        MSR 	MSP, R0         			            ; Restore process stack value
		BNE 	UL60730_register_init_ERROR
        
        MRS 	R0, MSP         			            ; Save process stack value
        LDR     R1, =0x55555554
		MSR 	MSP, R1         			            ; load process stack value
		MRS 	R2, MSP         			            ; Get back process stack value
		CMP 	R2, R1          			            ; Verify value
        MSR 	MSP, R0         			            ; Restore process stack value
		BNE 	UL60730_register_init_ERROR
				
		B		UL60730_register_init_ret
		
UL60730_register_init_ERROR	
		MOVS    R0, #0x3                                 ; UL60730_REGISTER_POST_FAIL  ((uint32_t)3)
        POP     {R4-R7, PC}
		
		NOP
                
        BX		LR

UL60730_register_init_ret
		MOVS    R0, #2                                   ; UL60730_REGISTER_POST_OK    ((uint32_t)2)
        POP     {R4-R7, PC}
 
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
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R1, =0xAAAAAAAA
		CMP     R0, R1
		BNE		UL60730_register_run_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R1, =0x55555555
		CMP     R0, R1
		BNE		UL60730_register_run_ERROR1	

		;--------------------------------------------------------------------------------
		; R2
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R2, =0xAAAAAAAA
		CMP     R0, R2
		BNE		UL60730_register_run_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R2, =0x55555555
		CMP     R0, R2
		BNE		UL60730_register_run_ERROR1		

		;--------------------------------------------------------------------------------
		; R3
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R3, =0xAAAAAAAA
		CMP     R0, R3
		BNE		UL60730_register_run_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R3, =0x55555555                
		CMP     R0, R3
		BNE		UL60730_register_run_ERROR1	

		;--------------------------------------------------------------------------------
		; R4
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R4, =0xAAAAAAAA
		CMP     R0,R4
		BNE		UL60730_register_run_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R4, =0x55555555
		CMP     R0, R4
		BNE     UL60730_register_run_ERROR1	

		;--------------------------------------------------------------------------------
		; R5
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R5, =0xAAAAAAAA
		CMP     R0, R5
		BNE		UL60730_register_run_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R5, =0x55555555
		CMP     R0, R5
		BNE		UL60730_register_run_ERROR1	

		;--------------------------------------------------------------------------------
		; R6
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R6, =0xAAAAAAAA
		CMP     R0, R6
		BNE		UL60730_register_run_ERROR1
        
        LDR     R0, =0x55555555
        LDR     R6, =0x55555555
		CMP     R0, R6
		BNE		UL60730_register_run_ERROR1		


		;--------------------------------------------------------------------------------
		; R7
		;--------------------------------------------------------------------------------
        LDR     R0, =0xAAAAAAAA
        LDR     R7, =0xAAAAAAAA
		CMP     R0, R7
		BNE	    UL60730_register_run_ERROR1

        LDR     R0, =0x55555555
        LDR     R7, =0x55555555
		CMP     R0, R7
		BNE		UL60730_register_run_ERROR1	

		B		UL60730_register_run_OK

UL60730_register_run_ERROR1 
		B			UL60730_register_run_ERROR

		;--------------------------------------------------------------------------------
		; R8
		;--------------------------------------------------------------------------------
UL60730_register_run_OK
        MOV     R1, R8                          ; bakc up R8 data
        LDR     R0, =0xAAAAAAAA
        MOV     R8, R0
		CMP     R0, R8
        MOV     R8, R1                          ; restore R8 data
		BNE		UL60730_register_run_ERROR
        
        MOV     R1, R8                          ; bakc up R8 data
        LDR     R0, =0x55555555
        MOV     R8, R0
		CMP     R0, R8
        MOV     R8, R1                          ; restore R8 data
		BNE     UL60730_register_run_ERROR		

		;--------------------------------------------------------------------------------
		; R9
		;--------------------------------------------------------------------------------
        MOV     R1, R9                          ; bakc up R9 data
        LDR     R0, =0xAAAAAAAA
        MOV     R9, R0
		CMP     R0, R9
        MOV     R9, R1                          ; restore R9 data
		BNE		UL60730_register_run_ERROR
        
        MOV     R1, R9                          ; bakc up R9 data
        LDR     R0, =0x55555555
        MOV     R9, R0
		CMP     R0, R9
        MOV     R9, R1                          ; restore R9 data
		BNE     UL60730_register_run_ERROR	

		;--------------------------------------------------------------------------------
		; R10
		;--------------------------------------------------------------------------------
        MOV     R1, R10                          ; bakc up R10 data
        LDR     R0, =0xAAAAAAAA
        MOV     R10, R0
		CMP     R0, R10
        MOV     R10, R1                          ; restore R10 data
		BNE		UL60730_register_run_ERROR
        
        MOV     R1, R10                          ; bakc up R10 data
        LDR     R0, =0x55555555
        MOV     R10, R0
		CMP     R0, R10
        MOV     R10, R1                          ; restore R10 data
		BNE		UL60730_register_run_ERROR		

		;--------------------------------------------------------------------------------
		; R11
		;--------------------------------------------------------------------------------
        MOV     R1, R11                          ; bakc up R11 data
        LDR     R0, =0xAAAAAAAA
        MOV     R11, R0
		CMP     R0, R11
        MOV     R11, R1                          ; restore R11 data
		BNE		UL60730_register_run_ERROR
        
        MOV     R1, R11                          ; bakc up R11 data
        LDR     R0, =0x55555555
        MOV     R11, R0
		CMP     R0, R11
        MOV     R11, R1                          ; restore R11 data
		BNE		UL60730_register_run_ERROR	

		;--------------------------------------------------------------------------------
		; R12
		;--------------------------------------------------------------------------------
        MOV     R1, R12                          ; bakc up R12 data
        LDR     R0, =0xAAAAAAAA
        MOV     R12, R0
		CMP     R0, R12
        MOV     R12, R1                          ; restore R12 data
		BNE		UL60730_register_run_ERROR

        MOV     R1, R12                          ; bakc up R12 data
        LDR     R0, =0x55555555
        MOV     R12, R0
		CMP     R0, R12
        MOV     R12, R1                          ; restore R12 data
		BNE		UL60730_register_run_ERROR		

		;--------------------------------------------------------------------------------
		; R14
		;--------------------------------------------------------------------------------
        MOV     R1, R14                          ; bakc up R14 data
        LDR     R0, =0xAAAAAAAA
        MOV     R14, R0
		CMP     R0, R14
        MOV     R14, R1                          ; restore R14 data
		BNE		UL60730_register_run_ERROR
        
        MOV     R1, R14                          ; bakc up R14 data
        LDR     R0, =0x55555555
        MOV     R14, R0
		CMP     R0, R14
        MOV     R14, R1                          ; restore R14 data
		BNE		UL60730_register_run_ERROR			
                
		B		UL60730_register_run_ret
		
UL60730_register_run_ERROR	
		MOVS    R0, #5                                  ; UL60730_REGISTER_BIST_FAIL   ((uint32_t)5)
        POP     {R4-R7, PC}
		NOP
		BX		LR
		
UL60730_register_run_ret 
		MOVS    R0, #4                                  ; UL60730_REGISTER_BIST_OK     ((uint32_t)4)
        POP     {R4-R7, PC}
		NOP 
        
		BX		LR
		
		END
			
		

