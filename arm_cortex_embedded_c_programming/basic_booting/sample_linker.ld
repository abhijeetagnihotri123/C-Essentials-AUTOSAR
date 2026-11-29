ENTRY(reset_handler)

MEMORY{

    FLASH (rx)  : ORIGIN = 0x20000000, LENGTH = 128K
    SRAM   (rwx) : ORIGIN = 0x08000000, LENGTH = 1024K
}

SECTIONS{

    .text : 
    {   
        *(.isr_vector)
        *(.text)
        . = ALIGN(4);
        _etext = .;
    }>FLASH

    .data :
    {
        _sdata = .; 
        *(.data)
        _edata = .;
        . = ALIGN(4); 
    }>SRAM AT>FLASH

    .bss :
    {
        _sbss = .;
        *(.bss)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    }>SRAM

}

