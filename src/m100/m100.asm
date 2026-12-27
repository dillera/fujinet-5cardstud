; m100.asm - Model 100 ROM and LCD glue for the 5 Card Stud port (z88dk,
; sccz80 smallc convention: arguments pushed left to right, result in HL).

    SECTION code_user
    PUBLIC  _lcd_out, _m100_delay, _m100_tone, _m100_cls, _m100_cursor
    PUBLIC  _lcd_chip, _lcd_addr, _lcd_buf

defc LCDSEL  = 0x753B    ; HL -> 2-byte chip select entry: ports B9, BA
defc LCDPUT  = 0x74F6    ; write E bytes from HL at LCD address B
defc LCDTBL  = 0x7643    ; chip select entries: top row 0-4, bottom row 5-9
defc ROMDLY  = 0x7657    ; DCR C / JNZ: 14 T-states a turn
defc SOUND   = 0x72C5    ; DE = timer divisor, B = length in 1/50 s
defc CLS     = 0x4231
defc CURON   = 0x4249
defc CUROFF  = 0x424E
defc DINIT   = 0xEC00    ; FUJI driver INIT (the kernel's RS-232)

; Write lcd_buf (5 bytes) to controller lcd_chip at address lcd_addr
; (page << 6 | column). Interrupts are held off so the ROM's timer
; interrupt (keyboard, cursor) cannot get between the select and the data.
_lcd_out:
    push    bc
    ld      a,(_lcd_chip)
    add     a,a
    ld      e,a
    ld      d,0
    ld      hl,LCDTBL
    add     hl,de
    di
    call    LCDSEL
    ld      a,(_lcd_addr)
    ld      b,a
    ld      e,5
    ld      hl,_lcd_buf
    call    LCDPUT
    ei                      ; the game always draws with interrupts on. (Don't
                            ; test RIM bit 3 for it: VirtualT returns it
                            ; inverted, and the keyboard scan would stop.)
    pop     bc
    ret

; void m100_delay(uint8_t ms)
_m100_delay:
    ld      hl,2
    add     hl,sp
    ld      a,(hl)
    or      a
    ret     z
    push    bc
dl1:
    ld      c,171           ; 171 * 14 T = 2394 T = 0.97 ms at 2.4576 MHz
    call    ROMDLY
    dec     a
    jp      nz,dl1
    pop     bc
    ret

; void m100_tone(uint16_t divisor, uint8_t len)
_m100_tone:
    push    bc
    ld      hl,4
    add     hl,sp
    ld      b,(hl)          ; len
    inc     hl
    inc     hl
    ld      e,(hl)
    inc     hl
    ld      d,(hl)
    ld      a,b
    or      a
    jp      z,to1
    call    SOUND
    call    DINIT           ; SOUND took the 8155 timer the UART runs on
to1:
    pop     bc
    ret

_m100_cls:
    push    bc
    call    CLS
    pop     bc
    ret

; void m100_cursor(bool on)
_m100_cursor:
    push    bc
    ld      hl,4
    add     hl,sp
    ld      a,(hl)
    or      a
    jp      z,cu1
    call    CURON
    pop     bc
    ret
cu1:
    call    CUROFF
    pop     bc
    ret

    SECTION bss_user
_lcd_chip:  defs 1
_lcd_addr:  defs 1
_lcd_buf:   defs 5
