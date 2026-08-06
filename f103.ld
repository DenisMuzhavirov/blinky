ENTRY(Reset_handler);

MEMORY {
  flash(rx) : ORIGIN = 0x08000000, LENGTH = 128K
  sram(rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

_estack = ORIGIN(sram) + LENGTH(sram);

SECTIONS {
  .vectors : { KEEP(*(.vectors)) } > flash /* reset value of stack ptr, then exception vectors */
  .text    : {      *(.text   )  } > flash
  .rodata  : {      *(.rodata )  } > flash /* read-only data (defined constants) */

  .data : {
    _sdata = .;
    *(.first_data)
    *(.data SORT(.data.*))
    _edata = .;
  } > sram AT > flash
  _sidata = LOADADDR(.data);
  
  .bss : {
    _sbss = .;
    *(.bss SORT(.bss.*) COMMON)
    _ebss = .;
  } > sram

  . = ALIGN(8);
  _end = .; /* for cmsis_gcc.h */
}
