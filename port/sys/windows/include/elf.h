// elf.h -- for Windows: as much of the ELF format as it takes to read the code of build/<module>.elf (mips.c)
#ifndef PORT_WINDOWS_ELF_H
#define PORT_WINDOWS_ELF_H

typedef struct {
    unsigned char   e_ident[16];
    unsigned short  e_type, e_machine;
    unsigned        e_version, e_entry, e_phoff, e_shoff, e_flags;
    unsigned short  e_ehsize, e_phentsize, e_phnum, e_shentsize, e_shnum, e_shstrndx;
} Elf32_Ehdr;

typedef struct {
    unsigned        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align;
} Elf32_Phdr;

#define PT_LOAD         1

#endif
