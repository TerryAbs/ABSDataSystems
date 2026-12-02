;File: WDC_Cstartup_02.asm
; 10/07/2003


     PW 128         ;Page Width (# of char/line) 
     PL 60          ;Page Length for HP Laser
     INCLIST ON     ;Add Include files in Listing

				;*********************************************
				;Test for Valid Processor defined in -D option
				;*********************************************

;****************************************************************************
;****************************************************************************
; End of testing for proper Command line Options for Assembly of this program
;****************************************************************************
;****************************************************************************

		title  "WDC65C02 'C' Compiler Startup Initialization V 1.00- WDC_Cstartup_02.asm"
		sttl 


; bgnpkhdr
;***************************************************************************
;  FILE_NAME: WDC_Cstartup_02.asm
;
;  DATA_RIGHTS: Western Design Center and R & C Services Proprietary
;               Copyright(C) 1980-2003
;               All rights reserved. Reproduction in any manner, 
;               in whole or in part, is strictly prohibited without
;               the prior written approval of R & C Services or 
;               Western Design Center.
;
;               Information contained in this publication regarding
;               device applications and the like is intended through
;               suggestion only and may be superseded by updates.  
;               It is your responsibility to ensure that your application
;               meets with your specifications.  No representation or
;               warranty is given and no liability is assumed by 
;               Western Design Center, Inc. with respect to the accuracy
;               or use of such information, or infringement of patents
;               or other intellectual property rights arising from such
;               use or otherwise.  Use of Western Design Center's products
;               as critical components in life support systems is not
;               authorized except with express written approval by
;               Western Design Center, Inc.'s.  No licenses are conveyed,
;               implicitly or otherwise, under any intellectual property rights.
;
;
;
;  TITLE: WDC_Cstartup_02.ASM
;
;  DESCRIPTION: This File describes the WDC SDS Startup Initialization for the 'C' Compiler.
;                This is for both the W65c02 and the W65c134
;
;                Program Flow
;
;                First we make sure we are in native mode.
;                Then we set up the stack pointer.
;                Then we set the data bank register.
;                Then we copy the initialized data.
;                Then we clear out the uninitialized data.
;                Then we call main.
;
;  DEFINED FUNCTIONS:
;          Undefined_IRQ
;                   - Process a Bad Interrupt Vector - send code & Hang!
;
;
;  SPECIAL_CONSIDERATIONS:
;
;
;  SHARED_DATA:
;          None
;
;  GLOBAL_MODULES:
;          None
;
;  LOCAL_MODULES:
;          See above in "DEFINED FUNCTIONS"
;
;  AUTHOR: Jim Goodnow II
;
;  CREATION DATE: March 11,1997
;
;  REVISION HISTORY
;     Name           Date         Description
;     ------------   ----------   ------------------------------------------------
;     R. Greenthal   10/07/2003   1.01 Initial
;
;
;
; NOTE:
;    Change the lines for each version - current version is 1.00

;
;
;***************************************************************************
;endpkhdr


;***************************************************************************
;                             Include Files
;***************************************************************************

	include	"zpage.inc"


;***************************************************************************
;                              Global Modules
;***************************************************************************
;None

;***************************************************************************
;                              External Modules
;***************************************************************************
;None

;***************************************************************************
;                              External Variables
;***************************************************************************
;None


;***************************************************************************
;                               Local Constants
;***************************************************************************
;


WDCMON_RAM_START	EQU	$00:FF1A


	****************************************************************
	*                                                              *
	*   Define a special section in case most of the               *
	*      code is not in bank 0.                                  *
	*                                                              *
	****************************************************************

MCH_STACK	EQU	$FF 

C_STACK		EQU	$7EFF

	****************************************************************
	*                                                              *
	*   NMI-triggered register-capture stub (VS Code debugger).    *
	*   Confirmed clear of zpage.inc's own allocation ($20-$6D).   *
	*   Must match ZpResumeFlag in the C# SerialLink.cs.            *
	*                                                              *
	****************************************************************

NMI_SAVE_A	EQU	$F0
NMI_SAVE_X	EQU	$F1
NMI_SAVE_Y	EQU	$F2
NMI_SAVE_SP	EQU	$F3	;CPU's S register at interrupt time, AFTER
				; hardware's 3 auto-pushed bytes (PCH,PCL,P) -
				; NOT the same thing as the C runtime's "SP" above
NMI_RESUME	EQU	$F4	;host WRITEBYTEs nonzero here to release the spin loop

	.page

;***************************************************************************
;                          RAM Section
;***************************************************************************
;   


	
	sttl "WDC_CStartup_02 Code"
	.page
;***************************************************************************
;***************************************************************************
;                    WDC_CStartup_02 Code Section
;***************************************************************************
;***************************************************************************


	chip	65C02


STARTUP	SECTION	OFFSET $FF1A

	xref  _BEG_DATA
	xref  _END_DATA
	xref  _ROM_BEG_DATA
	xref  _BEG_UDATA
	xref  _END_UDATA

	xdef	_START

;	CODE

_START:
START:
				;*************************************************
	sei			;Disable IRQ's until User/Application does a "cli"
				;*************************************************
	
	cld			; clear decimal mode
	ldx	#MCH_STACK	; get the hardware stack address
	txs			; and set the stack to it


	lda	#<C_STACK	; get the software stack address
	sta	SP
	lda	#>C_STACK
	sta	SP+1

	****************************************************************
	*                                                              *
	*    Next, we want to copy the initialized data from           *
	*      ROM to RAM.                                             *
	*                                                              *
	****************************************************************

	lda	#<_END_DATA-_BEG_DATA	;number of bytes to copy
	sta	R0
	lda	#>_END_DATA-_BEG_DATA
	sta	R0+1
	ora	R0
	beq	copydone		; nothing to do
	lda	#<_ROM_BEG_DATA		; get source into R1
	sta	R1
	lda	#>_ROM_BEG_DATA
	sta	R1+1
	lda	#<_BEG_DATA		; get dest into R2
	sta	R2
	lda	#>_BEG_DATA
	sta	R2+1
	ldy	#0
copyloop:
	lda	(R1),Y
	sta	(R2),Y
	iny
	bne	copyskip
	inc	R1+1
	inc	R2+1
copyskip:
	lda	R0
	bne	copyskip2
	dec	R0+1
	bmi	copydone
copyskip2:
	dec	R0
	bra	copyloop
copydone:

	****************************************************************
	*                                                              *
	*   Now, clear out the uninitialized data area.                *
	*    We assume that it is in the same bank as DATA.            *
	*                                                              *
	****************************************************************

	lda	#<_END_UDATA-_BEG_UDATA  ;get number of bytes to clear
	sta	R0
	lda	#>_END_UDATA-_BEG_UDATA
	sta	R0+1
	ora	R0
	beq	done
	lda	#<_BEG_UDATA		; get beginning of zeroes
	sta	R1
	lda	#>_BEG_UDATA
	sta	R1+1
	lda	#0			;get a zero for storing
	tay
loop:
	tya
	sta	(R1),y			; clear memory
	inc	R1
	bne	skip
	inc	R1+1
skip:
	lda	R0
	bne	skip2
	dec	R0+1
	bmi	done
skip2:
	dec	R0
	bra	loop			;continue till done
done:
				;*************************************************
;	cli			;Enable IRQ's User/Application
				;*************************************************

	****************************************************************
	*                                                              *
	*   Finally, transfer control to the real program.             *
	*                                                              *
	****************************************************************

	xref	_main
	jsr	_main
	brk

	xdef	IRQ
	xref	_IRQHandler
IRQ:	
	pha		; save Hardware registers
	phx
	phy
	ldx	#19
1?:
	lda	R0,X	;Save 20 byte tmp register area (R0 - R4)(See zpage.inc)
	pha
	dex
	bpl	1?
	ldx	#8
2?:
	lda	VAL-1,X	;Save 8 byte Stack Register area
	pha		; (VAL, SP,AFRAME, FRAME, LFRAME, and PC)
	dex		;(See zpage.inc)
	bne	2?
	jsr	_IRQHandler
	ldx	#-8
3?:
	pla
	sta	VAL+8,X	;Restore 8 byte Stack Register area
	inx
	bne	3?
	ldx	#-20
4?:
	pla
	sta	R0+20,X	;Restore 20 byte tmp register area
	inx
	bne	4?
	ply
	plx
	pla
	rti


DUMMY_IRQ:
		bra	DUMMY_IRQ

WDCMON_START	EQU	$FFBA
ROMSPACE EQU WDCMON_START-*  ;gives space left in the ROM BEFORE TABLES
	IF ROMSPACE<0
		EXIT         "Not Enough Memory for WDC_Cstartup_02.ASM - bumping into WDCMON! ! ! ! ! ! ! ! ! ! ! !"
	ENDIF
	TEXTCopyRight:  ASCII (c) Copyright ABS Data Systems, Inc 2026 V0.1
;        ENDS


	****************************************************************
	*                                                              *
	*   NMI_Handler - register capture for the VS Code debugger.   *
	*   Triggered when NMIB is pulsed by the programmer board      *
	*   (repurposed PRGMRAMROM line). On entry, hardware has       *
	*   ALREADY auto-pushed PCH, PCL, then P (P ends up on top of  *
	*   stack, at $0100+S+1) - A/X/Y are untouched and still hold  *
	*   their live pre-interrupt values.                           *
	*                                                              *
	*   Deliberately NOT in the STARTUP section above - that       *
	*   window is a fixed 192 bytes and is already   *
	*   full. This section has no fixed offset, so the linker      *
	*   places it wherever there's actual room (out with the rest  *
	*   of the compiled code), same as any other C module.         *
	*                                                              *
	****************************************************************

NMI_CODE	SECTION

	xdef	NMI_Handler
NMI_Handler:
	sta	NMI_SAVE_A	;A is still the live pre-interrupt value -
				; safe as the very first instruction
	stx	NMI_SAVE_X
	sty	NMI_SAVE_Y

	tsx			;X = current S, i.e. AFTER hardware's 3 auto-pushes
	stx	NMI_SAVE_SP	;host computes original SP as NMI_SAVE_SP + 3

	stz	NMI_RESUME	;clear before spinning, in case left set from before

NMI_Spin:
	lda	NMI_RESUME
	beq	NMI_Spin	;wait here until host WRITEBYTEs a nonzero value

	ldx	NMI_SAVE_X	;TSX above replaced the interrupted X value
	lda	NMI_SAVE_A	;the polling loop replaced the interrupted A value
	rti			;restores P and PC exactly as hardware saved them -
				; A and X were restored above; Y was never changed
	ENDS

VECTORS	SECTION OFFSET $FFFA
					;65C02 Interrupt Vectors
					; Common 8 bit Vectors for all CPUs

		dw	NMI_Handler	; $FFFA -  NMIRQ (ALL) (VS Code debugger)
		dw	START		; $FFFC -  RESET (ALL)
		dw	IRQ		; $FFFE -  IRQBRK (ALL)
	ENDS

	END
