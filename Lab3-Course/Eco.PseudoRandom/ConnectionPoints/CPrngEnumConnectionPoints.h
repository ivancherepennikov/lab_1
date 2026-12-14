/* Адаптация CROOTEnumConnectionPoints.h. Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#ifndef __C_PRNG_ENUM_CONNECTION_POINTS_H__
#define __C_PRNG_ENUM_CONNECTION_POINTS_H__
#include "IEcoSystem1.h"
#include "IEcoEnumConnectionPoints.h"
#include "IdEcoList1.h"
#include "IdEcoMemoryManager1.h"
typedef struct CPrngEnumConnectionPoints* CPrngEnumConnectionPointsPtr_t;
typedef struct CPrngEnumConnectionPoints {
    IEcoEnumConnectionPointsVTbl* m_pVTblIECP;
    uint32_t m_cRef, m_cIndex;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoConnectionPoint* point;
} CPrngEnumConnectionPoints;

int16_t createCPrngEnumConnectionPoints(IEcoMemoryAllocator1* mem, IEcoConnectionPoint* point, IEcoEnumConnectionPoints** out);
#endif
