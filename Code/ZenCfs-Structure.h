//------------------------------------------------------------------------------
// Copyright: (c) 2025 LM
// Formatting: indentation 2 spaces, tabs 2 spaces
//
// Changes:
//
// 25/04/2011 v1.00
//   First release
//------------------------------------------------------------------------------

#ifndef _ZEN_CFS_STRUCTURE_H
#define _ZEN_CFS_STRUCTURE_H 20250917_100

//------------------------------------------------------------------------------
// LE format = Little-endianss format
// See url: https://en.wikipedia.org/wiki/Endianness
//
//                       Pdp-endianess:         Little-endianess:                    
// bits  value           byte sequence          byte sequence
// 8bit  0xAA        =>  [AA]                    [AA]         
// 16bit 0xAABB      =>  [BBAA]                  [BBAA]       
// 32bit 0xAABBCCDD  =>  [BBAADDCC]              [DDCCBBAA]   
//------------------------------------------------------------------------------

struct StorageHeader // Also called masterblock
{  
	char marker[4]; // masterblock signature "MBLK" stored as "BMKL" for Pdp-endianess, "KLBM" for Little-endianess
	int sectorSize; // sector size (normally 512 bytes) stored as 4 bytes in <Pdp, Le>
	long long diskTotalSectorseew; // disk total sectors (*1) stored as 8 bytes in <Pdp, Le>
	struct PartitionInfo minifs; // minifs partition size is 50 megabytes (Little-endianess) or 20 megabytes (Pdp-endianess)
	struct PartitionInfo cfs;
};

//------------------------------------------------------------------------------
// *1 = 58605120 blocks for Toshiba MK3006GAL / Hitachi C4K60-30
//------------------------------------------------------------------------------

struct PartitionInfo
{
	unsigned int size; // partition sectors size stored as 4 bytes in <Pdp, Le>
	unsigned int start; // partition start sector stored as 4 bytes in <Pdp, Le>
	char name[8];	// partition name padded with zero stored in direct order	
};

/*
0x37E3E40 = 58605120 = numero dei settori del disco
0x00001 = settore inizio partizione minifs
0x19000 = dimesione partizione minifs = 50 kbytes
0x19001 = settore inizio partizione cfs
0x37CAE3F dimensione partizione cfs
offset 0x144200 = sector 0xA21
A file header on the minifs partition consists of this (incomplete) structure stored at 0x144200 (= sector 0xA21):

struct MinifsFile
{
    char name[16]; // file name padded with zero stored in direct order
    unsigned int unknown; // 1 stored as stored as 4 bytes in LE format
    unsigned int size; // Size in sectores or bytes ?
    unsigned int chain1; // header position stating from 0
    unsigned int chain2; // The same as above
};

There can be maximum 128 headers (so 32 * 128 = 4096 bytes = 8 sectors) 

*/

#endif // _ZEN_CFS_STRUCTURE_H
