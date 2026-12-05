PHDRS
{
    text PT_LOAD;
    data PT_LOAD;
    hornyjail PT_NULL;
    dynamic PT_DYNAMIC;
}


SECTIONS
{
  . = 0x0;
  .text : { *(.text) } :text
  .dynamic : { *(.dynamic) } :text :dynamic
  .rel.dyn : { *(.rel.dyn) } :text :dynamic
  .got : { *(.got) } :text
  .got.plt : { *(.got.plt) } :text
  .rodata : { *(.rodata) } :text
  .system_ref : { *(.system_ref) } :text
  .data.rel.ro : { *(.data.rel.ro) } :text

  . = 0x20060000;
  .data : { *(.data) } :data
  .bss : { *(.bss) } :data

  . = 0xF0000000;
  .dynstr : { *(.dynstr) } :hornyjail # Discard
}
