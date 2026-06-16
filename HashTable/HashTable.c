/*
 * HashTable.c
 *
 *  Created on: Jun 11, 2026
 *      Author: Ahmed El-Gaafrawy
 */

#include "HashTable.h"
#include <stdlib.h>

#define HASH_VALUE_NOT_VALID       (0xFFU)

#define HASHING_KEY(hash, key)     (((hash)* 31UL) + key)
#define ABSORB_HASH(hash)          ((hash) % HASH_TABLE_SIZE)


static void vidInsertData(strHashTable_t* pstrHashTable, u8 u8HashKey, char* pcKey, u32 u32Value);
static BOOL bKeyCompare(const char* pcKey1, const char* pcKey2);

static u8 u8HashingKey(const char* pcKey);


/**
 * @brief Creates and initializes a new hash table instance.
 *
 * This function allocates the necessary memory and initializes
 * the internal structure of a new hash table, preparing it for
 * subsequent insert and lookup operations.
 *
 * @param[in] void  No parameters required.
 *
 * @return strHashTable_t*
 * - Valid pointer : Hash table created and initialized successfully.
 * - NULL          : Memory allocation failed or initialization error.
 */
strHashTable_t* Hash_pstrCreate(void)
{
    return (strHashTable_t*)calloc(1U, sizeof(strHashTable_t));
}



/**
 * @brief Sets a value in the hash table for the given key.
 *
 * This function inserts or updates the value associated with the
 * specified key in the provided hash table. If the key already
 * exists, its value is overwritten with the new one.
 *
 * @param[in,out] pstrHashTable  Pointer to the hash table instance to modify.
 * @param[in]     pcKey          Pointer to the null-terminated string key.
 * @param[in]     u32Value       The value to associate with the given key.
 *
 * @return void
 */
void Hash_vidSetValue(strHashTable_t* pstrHashTable, char* pcKey, u32 u32Value)
{
    u8 u8HashKey = u8HashingKey(pcKey);

    if (HASH_VALUE_NOT_VALID != u8HashKey)
    {
        vidInsertData(pstrHashTable, u8HashKey, pcKey, u32Value);
    }
}








/**
 * @brief Computes the hash index for the given key.
 *
 * This function applies a hashing algorithm on the provided
 * null-terminated string key to produce a corresponding index
 * value used for bucket placement within the hash table.
 *
 * @param[in] pcKey  Pointer to the null-terminated string key to be hashed.
 *
 * @return u8
 * - Hash index value : Successfully computed hash index for the given key.
 */
static u8 u8HashingKey(const char* pcKey)
{
    u8 u8Hash = 0xFFU;
    if (pcKey != NULL)
    {
        u32 u32HashValue = 0;
        while(*pcKey)
        {
            u32HashValue = HASHING_KEY(u32HashValue, *pcKey);
            pcKey++;
        }
        u8Hash = ABSORB_HASH(u32HashValue);
    }

    return u8Hash;
}


/**
 * @brief Inserts a key-value pair into the hash table at the given hash index.
 *
 * This function stores the provided key and its associated value
 * into the appropriate bucket of the hash table, determined by
 * the pre-computed hash key index.
 *
 * @param[in,out] pstrHashTable  Pointer to the hash table instance to insert into.
 * @param[in]     u8HashKey      Pre-computed hash index indicating the target bucket.
 * @param[in]     pcKey          Pointer to the null-terminated string key to store.
 * @param[in]     u32Value       The value to associate with the given key.
 *
 * @return void
 */
static void vidInsertData(strHashTable_t* pstrHashTable, u8 u8HashKey, char* pcKey, u32 u32Value)
{
    if (pstrHashTable->apstrDataSlots[u8HashKey] == NULL)
    {
        pstrHashTable->apstrDataSlots[u8HashKey] = calloc(1U, sizeof(strHashSlot_t));
        strHashSlot_t* pstrSlotAddress = pstrHashTable->apstrDataSlots[u8HashKey];

        pstrSlotAddress->pcKey = pcKey;
        pstrSlotAddress->u32Value = u32Value;
        pstrSlotAddress->pstrNextElement = NULL;
    }
    else
    {
        BOOL bIsKeyUpdated = FALSE;
        strHashSlot_t* pstrCurrentSlot = pstrHashTable->apstrDataSlots[u8HashKey];
        while (pstrCurrentSlot != NULL)
        {
            if (TRUE == bKeyCompare(pstrCurrentSlot->pcKey, pcKey))
            {
                bIsKeyUpdated = TRUE;
                pstrCurrentSlot->u32Value = u32Value;
                break;
            }
            pstrCurrentSlot = pstrCurrentSlot->pstrNextElement;
        }

        if (bIsKeyUpdated == FALSE)
        {
            pstrCurrentSlot = pstrHashTable->apstrDataSlots[u8HashKey];

            strHashSlot_t* pstrNewSlot = calloc(1U, sizeof(strHashSlot_t));

            pstrNewSlot->pcKey = pcKey;
            pstrNewSlot->u32Value = u32Value;
            pstrNewSlot->pstrNextElement = pstrCurrentSlot;
            pstrHashTable->apstrDataSlots[u8HashKey] = pstrNewSlot;
        }
    }
}

strHashSlot_t* pstrFindKeyInSlot(strHashTable_t* pstrHashTable, u8 u8HashKey)
{

}


/**
 * @brief Compares two string keys for equality.
 *
 * This function performs a character-by-character comparison
 * between two null-terminated string keys to determine whether
 * they are identical.
 *
 * @param[in] pcKey1  Pointer to the first null-terminated string key.
 * @param[in] pcKey2  Pointer to the second null-terminated string key.
 *
 * @return BOOL
 * - TRUE  : Both keys are identical.
 * - FALSE : Keys are different.
 */
static BOOL bKeyCompare(const char* pcKey1, const char* pcKey2)
{
    u8 u8Index = 0U;
    while(pcKey1[u8Index] && pcKey2[u8Index])
    {
        if (pcKey1[u8Index] != pcKey2[u8Index])
            return FALSE;
        u8Index++;
    }
    return (pcKey1[u8Index] == pcKey2[u8Index]);
}


