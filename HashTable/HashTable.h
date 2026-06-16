/*
 * HashTable.h
 *
 *  Created on: Jun 11, 2026
 *      Author: Ahmed El-Gaafrawy
 */

#ifndef HASHTABLE_H_
#define HASHTABLE_H_

#include "Types.h"

#define HASH_TABLE_SIZE              (32U)

typedef struct _Hash_Table_Slot_
{
    char* pcKey; // can be changed to any datatype you need later "must be Unique"
    u32 u32Value; // can be changed to any datatype you need later "it cn be anything related to unique-key"
    struct _Hash_Table_Slot_* pstrNextElement; // Carry the next element address to be linked
}strHashSlot_t;

typedef struct _Hash_Table_
{
    strHashSlot_t* apstrDataSlots[HASH_TABLE_SIZE];
}strHashTable_t;


strHashTable_t* Hash_pstrCreate(void);

void Hash_vidSetValue(strHashTable_t* pstrHashTable, char* pcKey, u32 u32Value);

#endif /* HASHTABLE_H_ */