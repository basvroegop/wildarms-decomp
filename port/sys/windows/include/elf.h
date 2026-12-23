// elf.h -- for Windows: as much of the ELF format as it takes to read the symbols and the code of build/<module>.elf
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

typedef struct {
    unsigned        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info, sh_addralign, sh_entsize;
} Elf32_Shdr;

typedef struct {
    unsigned        st_name, st_value, st_size;
    unsigned char   st_info, st_other;
    unsigned short  st_shndx;
} Elf32_Sym;

#define PT_LOAD         1
#define SHN_UNDEF       0
#define SHT_PROGBITS    1
#define SHT_SYMTAB      2

#endif
