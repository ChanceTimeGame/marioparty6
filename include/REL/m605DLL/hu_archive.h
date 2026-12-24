/* hu_archive.h -- a data file in HSD's archive format (hu_archive.cpp): a relocated data block whose public
 * symbols are found by name. */
#ifndef M605DLL_HU_ARCHIVE_H
#define M605DLL_HU_ARCHIVE_H

#include "REL/m605DLL/game.h"

class IArchive {
public:
    virtual ~IArchive() {}
    virtual void *getData(const char *name) = 0;
};

class CArchive : public IArchive {
public:
    struct Header {
        u32 totalSize; /* 0x00 */
        u32 dataSize;  /* 0x04 */
        u32 relocNum;  /* 0x08 u32 entries */
        u32 publicNum; /* 0x0C */
        u32 externNum; /* 0x10 8-byte entries */
        u8 version[4]; /* 0x14 */
        struct Pad {
            u32 pad[2];
        } pad; /* 0x18 */
    };
    struct Public {
        u32 dataOfs; /* 0x0 into the data block */
        u32 nameOfs; /* 0x4 into the string table */
    };

    CArchive(int dataNum);
    virtual ~CArchive() {}
    void relocate();
    int GetPublicNum();
    void *getPublicData(int idx);
    int init(void *raw, int unused);
    const char *getPublicName(int idx);
    void *findPublic(const char *name);
    virtual void *getData(const char *name);

private:
    Header m_header;   /* 0x04 */
    u8 *m_data;        /* 0x24 */
    u32 *m_reloc;      /* 0x28 */
    Public *m_public;  /* 0x2C */
    void *m_extern;    /* 0x30 */
    char *m_strings;   /* 0x34 */
    u8 m_unk38[8];     /* 0x38 */
    int m_valid;       /* 0x40 */
    void *m_raw;       /* 0x44 */
    void *m_file;      /* 0x48 */
    bool m_relocated;  /* 0x4C */
};

#endif
