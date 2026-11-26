ENTRY(reset_handler)

MEMORY{

    SRAM(rwx):ORIGIN=0x20000000 , LENGTH=128K
    FLASH(rx):ORIGIN=0x08000000, LENGTH=1024K
}

SECTIONS{

    .text: 
    {   
        *(.isr_vector)
        *(.text)
    }>FLASH

    .data:
    {
        *(.data)
    }>SRAM AT>FLASH

}

