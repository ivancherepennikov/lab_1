/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IEcoMemoryAllocator1
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов IEcoMemoryAllocator1
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "IEcoSystem1.h"
#include "CEcoMemoryManager1Lab.h"


/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция QueryInterface для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_QueryInterface(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    /* Проверка и получение запрошенного интерфейса */
    if ( IsEqualUGUID(riid, &IID_IEcoMemoryManager1) ) {
        *ppv = &pCMe->m_pVTblIMgr;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoMemoryAllocator1) ) {
        *ppv = &pCMe->m_pVTblIMem;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoVirtualMemory1) ) {
        *ppv = &pCMe->m_pVTblIVirtual;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
        *ppv = &pCMe->m_pVTblIMgr;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else {
        *ppv = 0;
        return ERR_ECO_NOINTERFACE;
    }

    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция AddRef для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_AddRef(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 ) {
        return -1;
    }

    return atomicincrement_int32_t(&pCMe->m_cRef);
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция Release для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Release(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 ) {
        return -1;
    }

    /* Уменьшение счетчика ссылок на компонент */
    atomicdecrement_int32_t(&pCMe->m_cRef);

    /* В случае обнуления счетчика, освобождение данных экземпляра */
    if ( pCMe->m_cRef == 0 ) {
        deleteCEcoMemoryManager1Lab_623E1838((IEcoMemoryManager1*)pCMe);
        return 0;
    }
    return pCMe->m_cRef;
}

/*
 *
 * <сводка>
 *   Функция Alloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Alloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
    LAB_BLOCK* pBlock = (LAB_BLOCK*)pCMe->m_pHeapStart;
    LAB_BLOCK* pBest = 0;
    LAB_BLOCK* pRest = 0;

    /* Выравнивание на 16 байт; 0 и переполнение дают size == 0 */
    size = (size + 15) & ~15u;
    if (size == 0) {
        return 0;
    }

    /* Best Fit: наименьший свободный блок, в который помещается запрос */
    for (; (char_t*)pBlock < pCMe->m_pHeapEnd; pBlock = LAB_NEXT(pBlock)) {
        if (!pBlock->used && pBlock->size >= size && (pBest == 0 || pBlock->size < pBest->size)) {
            pBest = pBlock;
        }
    }
    if (pBest == 0) {
        return 0;
    }

    /* Разбиение: остаток становится новым свободным блоком */
    if (pBest->size >= size + 2 * sizeof(LAB_BLOCK)) {
        pRest = (LAB_BLOCK*)((char_t*)(pBest + 1) + size);
        pRest->size = pBest->size - size - sizeof(LAB_BLOCK);
        pRest->used = 0;
        pBest->size = size;
    }
    pBest->used = 1;
    pCMe->m_iBlockNum++;
    pCMe->m_iAllocSize += (uint32_t)pBest->size;
    return pBest + 1;
}

/*
 *
 * <сводка>
 *   Функция Free
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Free(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
    LAB_BLOCK* pBlock = (LAB_BLOCK*)pCMe->m_pHeapStart;
    LAB_BLOCK* pPrev = 0;
    LAB_BLOCK* pNext = 0;

    /* Чужой указатель и повторное освобождение игнорируются */
    while ((char_t*)pBlock < pCMe->m_pHeapEnd && (voidptr_t)(pBlock + 1) != pv) {
        pPrev = pBlock;
        pBlock = LAB_NEXT(pBlock);
    }
    if ((char_t*)pBlock >= pCMe->m_pHeapEnd || !pBlock->used) {
        return;
    }
    pBlock->used = 0;
    pCMe->m_iBlockNum--;
    pCMe->m_iAllocSize -= (uint32_t)pBlock->size;

    /* Слияние с соседними свободными блоками */
    pNext = LAB_NEXT(pBlock);
    if ((char_t*)pNext < pCMe->m_pHeapEnd && !pNext->used) {
        pBlock->size += sizeof(LAB_BLOCK) + pNext->size;
    }
    if (pPrev != 0 && !pPrev->used) {
        pPrev->size += sizeof(LAB_BLOCK) + pBlock->size;
    }
}

/*
 *
 * <сводка>
 *   Функция Realloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Realloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv, /* in */ uint32_t size) {
    char_t* pOld = (char_t*)pv;
    char_t* pNew = (char_t*)CEcoMemoryAllocator1Lab_623E1838_Alloc(me, size);
    uint32_t i = 0;

    if (pNew != 0 && pv != 0) {
        for (i = 0; i < size && i < ((LAB_BLOCK*)pv - 1)->size; i++) {
            pNew[i] = pOld[i];
        }
        CEcoMemoryAllocator1Lab_623E1838_Free(me, pv);
    }
    return pNew;
}

/*
 *
 * <сводка>
 *   Функция Copy
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Copy(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ voidptr_t pvSrc, /* in */ uint32_t size) {
    uint32_t i = 0;

    for (i = 0; i < size; i++) {
        ((char_t*)pvDst)[i] = ((char_t*)pvSrc)[i];
    }
    return pvDst;
}

/*
 *
 * <сводка>
 *   Функция Fill
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Fill(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ char_t Fill, /* in */ uint32_t size) {
    uint32_t i = 0;

    for (i = 0; i < size; i++) {
        ((char_t*)pvDst)[i] = Fill;
    }
    return pvDst;
}

/*
 *
 * <сводка>
 *   Функция Compare
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Compare(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv1, /* in */ voidptr_t pv2, /* in */ uint32_t size) {
    uint32_t i = 0;

    for (i = 0; i < size; i++) {
        if (((byte_t*)pv1)[i] != ((byte_t*)pv2)[i]) {
            return ((byte_t*)pv1)[i] < ((byte_t*)pv2)[i] ? -1 : 1;
        }
    }
    return 0;
}
