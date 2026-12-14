/* Адаптация CROOTConnectionPoint.h. Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#ifndef __C_PRNG_CONNECTION_POINT_H__
#define __C_PRNG_CONNECTION_POINT_H__
#include "IEcoConnectionPoint.h"
#include "IEcoConnectionPointContainer.h"
#include "IdEcoList1.h"
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
typedef struct CPrngConnectionPoint* CPrngConnectionPointPtr_t;
typedef struct CPrngConnectionPoint {
    IEcoConnectionPointVTbl* m_pVTblICP;
    IEcoConnectionPointContainer* m_pICPC;
    const UGUID* m_piid;
    uint32_t m_cNextCookie;
    IEcoList1* m_pSinkList;
    IEcoMemoryAllocator1* m_pIMem;
} CPrngConnectionPoint;
void initCPrngConnectionPoint(CPrngConnectionPoint*, IEcoSystem1*, IEcoMemoryAllocator1*,
                              IEcoConnectionPointContainer*, const UGUID*);
void deleteCPrngConnectionPoint(CPrngConnectionPoint*);
#endif
