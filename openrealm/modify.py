from pathlib import Path
def edit(path,old,new):
 p=Path(path);s=p.read_text();assert s.count(old)==1,old;p.write_text(s.replace(old,new))
edit('common/main.c','    bool data = 0;', '''    bool data = 0;
#ifdef KUBAN_NATIVE
    extern int KW_Start(int *, char ***);
    if (argc==1 && !KW_Start(&argc, &argv)) return 0;
#endif''')
edit('common/common.c','    FS_AddArchiveScanDirectory(dirname, &scan);','''    FS_AddArchiveScanDirectory(dirname, &scan);
#ifdef KUBAN_NATIVE
    extern int KW_Mount(const char *);
    if (!scan.count && KW_Mount(dirname))
        fprintf(stderr, "Kuban: local CASC mounted.\\n");
#endif''')
edit('common/common.c','    handle_t looseNestedFile = FS_OpenNestedLooseFile(fileName);','''#ifdef KUBAN_NATIVE
    extern handle_t KW_OpenAsset(const char *);
    handle_t asset = KW_OpenAsset(fileName);
    if (asset) return asset;
#endif
    handle_t looseNestedFile = FS_OpenNestedLooseFile(fileName);''')
edit('common/common.c','    if (!filename || !*filename || !callback) return;','''    if (!filename || !*filename || !callback) return;
#ifdef KUBAN_NATIVE
    extern unsigned char *KW_Read(const char *, unsigned int *);
    unsigned int length=0;
    unsigned char *chunk=KW_Read(filename,&length);
    if (chunk) { callback(chunk,length,ud); free(chunk); }
#endif''')
edit('common/mpq.c','} mpqFile_t;', '''} mpqFile_t;
#ifdef KUBAN_NATIVE
handle_t KW_OpenAsset(const char *name) {
    extern unsigned char *KW_Read(const char *, unsigned int *);
    unsigned int size=0;
    unsigned char *ptr=KW_Read(name,&size);
    if (!ptr) return NULL;
    mpqFile_t *file=calloc(1,sizeof(*file));
    if (!file) { free(ptr); return NULL; }
    file->owner_memory=ptr;
    file->file_size=size;
    return (handle_t)file;
}
#endif''')
edit('common/mpq.c','    mpq = mpqfile->archive;', '''#ifdef KUBAN_NATIVE
    if (!mpqfile->archive && mpqfile->owner_memory) {
        uint32_t pos=mpqfile->current_pos;
        uint32_t left=pos<mpqfile->file_size?mpqfile->file_size-pos:0;
        uint32_t take=toRead<left?toRead:left;
        if(take) memcpy(buffer,mpqfile->owner_memory+pos,take);
        mpqfile->current_pos+=take;
        if(bytesRead) *bytesRead=take;
        return true;
    }
#endif
    mpq = mpqfile->archive;''')
edit('common/main.c','"%s/%s", home, BZ_GAME','"%s/%s", home, "KubanWar2"')
