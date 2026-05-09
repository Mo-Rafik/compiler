; --- CODE ASSEMBLEUR 8086 GENERE ---
.MODEL SMALL
.STACK 100h

.DATA
    j DW ?
    k DW ?
    Max DW ?
    x DW ?
    y DW ?
    z DW ?
    Tabfloat DW 30 DUP(0)
    moyenne DW ?
    Pi DW ?
    Tabint DW 50 DUP(0)
    a DW ?
    somme DW ?
    b DW ?
    i DW ?
    T1 DW ?
    T2 DW ?
    T3 DW ?
    T4 DW ?
    T5 DW ?
    T6 DW ?
    T7 DW ?
    T8 DW ?
    T9 DW ?
    T10 DW ?
    T11 DW ?
    T12 DW ?
    T13 DW ?
    T14 DW ?
    T15 DW ?
    T16 DW ?
    T17 DW ?
    T18 DW ?
    T19 DW ?
    T20 DW ?
    T21 DW ?
    T22 DW ?
    T23 DW ?
    T24 DW ?
    T25 DW ?
    T26 DW ?
    T27 DW ?
    T28 DW ?
    T29 DW ?
    T30 DW ?
    T31 DW ?
    T32 DW ?
    T33 DW ?
    T34 DW ?
    T35 DW ?
    T36 DW ?
    T37 DW ?
    T38 DW ?
    T39 DW ?
    T40 DW ?
    T41 DW ?
    T42 DW ?
    T43 DW ?
    MSG_82 DB "Valeur finale de x: $"
    MSG_84 DB "Somme: $"
    MSG_86 DB "Moyenne: $"
    newline DB 13, 10, '$'

.CODE
START:
    MOV AX, @DATA
    MOV DS, AX

QUAD_0:
    MOV somme, 0
QUAD_1:
    MOV moyenne, 0.000000
QUAD_2:
    MOV Pi, 3.141590
QUAD_3:
    MOV Max, 100
QUAD_4:
    MOV x, 10
QUAD_5:
    MOV y, 5
QUAD_6:
    MOV z, 2
QUAD_7:
    MOV a, 2.500000
QUAD_8:
    MOV T1, 5.64159
QUAD_9:
    MOV T2, 11.2832
QUAD_10:
    MOV b, 11.2832
QUAD_11:
    MOV T3, 10
QUAD_12:
    MOV T4, 20
QUAD_13:
    MOV Tabint[0], 20
QUAD_14:
QUAD_15:
QUAD_16:
    MOV Tabfloat[1], 7.3916
QUAD_17:
QUAD_18:
QUAD_19:
QUAD_20:
QUAD_21:
QUAD_22:
QUAD_23:
QUAD_24:
    CMP 1, 0
    JE QUAD_46
QUAD_25:
    MOV AX, x
    ADD AX, y
    MOV T14, AX
QUAD_26:
    MOV AX, T14
    ADD AX, 2
    MOV T15, AX
QUAD_27:
    MOV AX, T15
    MOV somme, AX
QUAD_28:
    MOV i, 0
QUAD_29:
    MOV AX, i
    CMP AX, 10
    JLE QUAD_29_TRUE
    MOV T16, 0
    JMP QUAD_29_END
QUAD_29_TRUE:
    MOV T16, 1
QUAD_29_END:
QUAD_30:
    CMP T16, 0
    JE QUAD_45
QUAD_31:
    MOV AX, Tabint[i]
    ADD AX, i
    MOV T17, AX
QUAD_32:
    MOV AX, T17
    MOV Tabint[i], AX
QUAD_33:
    MOV AX, i
    CMP AX, 5
    JL QUAD_33_TRUE
    MOV T18, 0
    JMP QUAD_33_END
QUAD_33_TRUE:
    MOV T18, 1
QUAD_33_END:
QUAD_34:
    MOV AX, Tabint[i]
    CMP AX, 10
    JG QUAD_34_TRUE
    MOV T19, 0
    JMP QUAD_34_END
QUAD_34_TRUE:
    MOV T19, 1
QUAD_34_END:
QUAD_35:
    MOV AX, T18
    AND AX, T19
    MOV T20, AX
QUAD_36:
    CMP T20, 0
    JE QUAD_40
QUAD_37:
    MOV AX, Tabint[i]
    MOV BX, 1.500000
    IMUL BX
    MOV T21, AX
QUAD_38:
    MOV AX, T21
    MOV Tabfloat[i], AX
QUAD_39:
    JMP QUAD_42
QUAD_40:
    MOV AX, Tabint[i]
    CWD
    MOV BX, 2.000000
    IDIV BX
    MOV T22, AX
QUAD_41:
    MOV AX, T22
    MOV Tabfloat[i], AX
QUAD_42:
    MOV AX, i
    ADD AX, 1
    MOV T23, AX
QUAD_43:
    MOV AX, T23
    MOV i, AX
QUAD_44:
    JMP QUAD_29
QUAD_45:
    JMP QUAD_47
QUAD_46:
    MOV somme, 0
QUAD_47:
    MOV AX, x
    CMP AX, 100
    JLE QUAD_47_TRUE
    MOV T24, 0
    JMP QUAD_47_END
QUAD_47_TRUE:
    MOV T24, 1
QUAD_47_END:
QUAD_48:
QUAD_49:
QUAD_50:
QUAD_51:
QUAD_52:
    CMP T24, 0
    JE QUAD_67
QUAD_53:
    MOV AX, x
    ADD AX, 1
    MOV T29, AX
QUAD_54:
    MOV AX, T29
    MOV x, AX
QUAD_55:
    MOV AX, x
    CMP AX, y
    JE QUAD_55_TRUE
    MOV T30, 0
    JMP QUAD_55_END
QUAD_55_TRUE:
    MOV T30, 1
QUAD_55_END:
QUAD_56:
    CMP T30, 0
    JE QUAD_56_NOT_TRUE
    MOV T31, 0
    JMP QUAD_56_NOT_END
QUAD_56_NOT_TRUE:
    MOV T31, 1
QUAD_56_NOT_END:
QUAD_57:
    CMP T31, 0
    JE QUAD_66
QUAD_58:
    MOV AX, y
    ADD AX, 1
    MOV T32, AX
QUAD_59:
    MOV AX, T32
    MOV y, AX
QUAD_60:
    MOV AX, x
    ADD AX, 1
    MOV T33, AX
QUAD_61:
    MOV AX, Tabint[0]
    ADD AX, Tabint[1]
    MOV T34, AX
QUAD_62:
    MOV AX, x
    SUB AX, T32
    MOV T35, AX
QUAD_63:
    MOV AX, T34
    IMUL T35
    MOV T36, AX
QUAD_64:
    MOV AX, T36
    MOV Tabint[T33], AX
QUAD_65:
    JMP QUAD_55
QUAD_66:
    JMP QUAD_47
QUAD_67:
    MOV j, 1
QUAD_68:
    MOV AX, j
    CMP AX, 20
    JLE QUAD_68_TRUE
    MOV T37, 0
    JMP QUAD_68_END
QUAD_68_TRUE:
    MOV T37, 1
QUAD_68_END:
QUAD_69:
    CMP T37, 0
    JE QUAD_79
QUAD_70:
    MOV AX, j
    SUB AX, 1
    MOV T38, AX
QUAD_71:
    MOV AX, Tabfloat[T38]
    ADD AX, Tabfloat[j]
    MOV T39, AX
QUAD_72:
    MOV AX, T39
    CWD
    MOV BX, 2.000000
    IDIV BX
    MOV T40, AX
QUAD_73:
    MOV AX, T40
    MOV Tabfloat[j], AX
QUAD_74:
    MOV AX, moyenne
    ADD AX, Tabfloat[j]
    MOV T41, AX
QUAD_75:
    MOV AX, T41
    MOV moyenne, AX
QUAD_76:
    MOV AX, j
    ADD AX, 1
    MOV T42, AX
QUAD_77:
    MOV AX, T42
    MOV j, AX
QUAD_78:
    JMP QUAD_68
QUAD_79:
    MOV AX, moyenne
    CWD
    MOV BX, 20.000000
    IDIV BX
    MOV T43, AX
QUAD_80:
    MOV AX, T43
    MOV moyenne, AX
QUAD_81:
    CALL READ_NUM
    MOV x, AX
QUAD_82:
    LEA DX, MSG_82
    MOV AH, 09h
    INT 21H
    LEA DX, newline
    MOV AH, 09h
    INT 21H
QUAD_83:
    MOV AX, x
    CALL PRINT_NUM
    LEA DX, newline
    MOV AH, 09h
    INT 21H
QUAD_84:
    LEA DX, MSG_84
    MOV AH, 09h
    INT 21H
    LEA DX, newline
    MOV AH, 09h
    INT 21H
QUAD_85:
    MOV AX, somme
    CALL PRINT_NUM
    LEA DX, newline
    MOV AH, 09h
    INT 21H
QUAD_86:
    LEA DX, MSG_86
    MOV AH, 09h
    INT 21H
    LEA DX, newline
    MOV AH, 09h
    INT 21H
QUAD_87:
    MOV AX, moyenne
    CALL PRINT_NUM
    LEA DX, newline
    MOV AH, 09h
    INT 21H
QUAD_88:

    MOV AH, 4CH
    INT 21H

; --- Sous-programme: Afficher un entier (AX) ---
PRINT_NUM PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    CMP AX, 0
    JGE PN_POSITIVE
    PUSH AX
    MOV DL, '-'
    MOV AH, 02h
    INT 21H
    POP AX
    NEG AX
PN_POSITIVE:
    MOV CX, 0
    MOV BX, 10
PN_LOOP1:
    MOV DX, 0
    DIV BX
    PUSH DX
    INC CX
    CMP AX, 0
    JNE PN_LOOP1
PN_LOOP2:
    POP DX
    ADD DL, 30h
    MOV AH, 02h
    INT 21H
    LOOP PN_LOOP2
    POP DX
    POP CX
    POP BX
    POP AX
    RET
PRINT_NUM ENDP

; --- Sous-programme: Lire un entier (retour dans AX) ---
READ_NUM PROC
    PUSH BX
    PUSH CX
    PUSH DX
    MOV BX, 0
    MOV CX, 1 ; Signe (1=positif, -1=negatif)
    MOV AH, 01h
    INT 21H
    CMP AL, '-'
    JNE RN_CHECK_DIGIT
    MOV CX, -1
    JMP RN_READ_LOOP
RN_CHECK_DIGIT:
    CMP AL, 0Dh
    JE RN_END
    CMP AL, '0'
    JL RN_READ_LOOP
    CMP AL, '9'
    JG RN_READ_LOOP
    SUB AL, '0'
    MOV AH, 0
    MOV BX, AX
RN_READ_LOOP:
    MOV AH, 01h
    INT 21H
    CMP AL, 0Dh
    JE RN_END
    CMP AL, '0'
    JL RN_READ_LOOP
    CMP AL, '9'
    JG RN_READ_LOOP
    SUB AL, '0'
    MOV AH, 0
    PUSH AX
    MOV AX, BX
    MOV BX, 10
    MUL BX
    POP BX
    ADD BX, AX
    JMP RN_READ_LOOP
RN_END:
    MOV AX, BX
    CMP CX, -1
    JNE RN_RET
    NEG AX
RN_RET:
    POP DX
    POP CX
    POP BX
    RET
READ_NUM ENDP

END START
