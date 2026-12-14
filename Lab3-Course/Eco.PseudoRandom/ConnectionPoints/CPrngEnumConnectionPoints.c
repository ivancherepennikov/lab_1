/* Адаптация CROOTEnumConnectionPoints.c. Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#include "CPrngEnumConnectionPoints.h"

static int16_t ECOCALLMETHOD CPrngEnumConnectionPoints_QueryInterface(IEcoEnumConnectionPointsPtr_t me, const UGUID* riid, void** ppv) {
    if (!me || !riid || !ppv) return ERR_ECO_POINTER;
    if (IsEqualUGUID(riid, &IID_IEcoUnknown) || IsEqualUGUID(riid, &IID_IEcoEnumConnectionPoints)) {
        *ppv = me;
    }
    else {
        *ppv = 0;
        return ERR_ECO_NOINTERFACE;
    }
    me->pVTbl->AddRef(me);
    return 0;
}

static uint32_t ECOCALLMETHOD CPrngEnumConnectionPoints_AddRef(IEcoEnumConnectionPointsPtr_t me) {
    CPrngEnumConnectionPoints* pCMe = (CPrngEnumConnectionPoints*)me;
    return ++pCMe->m_cRef;
}

static uint32_t ECOCALLMETHOD CPrngEnumConnectionPoints_Release(IEcoEnumConnectionPointsPtr_t me) {
    CPrngEnumConnectionPoints* pCMe = (CPrngEnumConnectionPoints*)me;
    IEcoMemoryAllocator1* mem = pCMe->m_pIMem;
    if (--pCMe->m_cRef) return pCMe->m_cRef;
    pCMe->point->pVTbl->Release(pCMe->point);
    mem->pVTbl->Free(mem, pCMe);
    mem->pVTbl->Release(mem);
    return 0;
}

static int16_t ECOCALLMETHOD CPrngEnumConnectionPoints_Next(IEcoEnumConnectionPointsPtr_t me, uint32_t cConnections, struct IEcoConnectionPoint **ppCP, uint32_t *pcFetched) {
    CPrngEnumConnectionPoints* pCMe = (CPrngEnumConnectionPoints*)me;
    uint32_t count = 0;
    if (!me || !ppCP || (!pcFetched && cConnections > 1)) return ERR_ECO_POINTER;
    while (pCMe->m_cIndex < 1 && count < cConnections) {
        pCMe->point->pVTbl->AddRef(pCMe->point);
        ppCP[count] = pCMe->point;
        ++count;
        ++pCMe->m_cIndex;
    }
    if (pcFetched) *pcFetched = count;
    return count == cConnections ? 0 : -1;
}

static int16_t ECOCALLMETHOD CPrngEnumConnectionPoints_Skip(IEcoEnumConnectionPointsPtr_t me, uint32_t cConnections) {
    CPrngEnumConnectionPoints* pCMe = (CPrngEnumConnectionPoints*)me;
    uint32_t left;
    if (!me) return ERR_ECO_POINTER;
    left = 1 - pCMe->m_cIndex;
    pCMe->m_cIndex += cConnections < left ? cConnections : left;
    return cConnections <= left ? 0 : -1;
}

static int16_t ECOCALLMETHOD CPrngEnumConnectionPoints_Reset(IEcoEnumConnectionPointsPtr_t me) {
    CPrngEnumConnectionPoints* pCMe = (CPrngEnumConnectionPoints*)me;
    if (!me) return ERR_ECO_POINTER;
    pCMe->m_cIndex = 0;
    return 0;
}

static int16_t ECOCALLMETHOD CPrngEnumConnectionPoints_Clone(IEcoEnumConnectionPointsPtr_t me, struct IEcoEnumConnectionPoints **ppEnum) {
    CPrngEnumConnectionPoints* pCMe = (CPrngEnumConnectionPoints*)me;
    int16_t result;
    if (!me || !ppEnum) return ERR_ECO_POINTER;
    result = createCPrngEnumConnectionPoints(pCMe->m_pIMem, pCMe->point, ppEnum);
    if (!result) ((CPrngEnumConnectionPoints*)*ppEnum)->m_cIndex = pCMe->m_cIndex;
    return result;
}

static IEcoEnumConnectionPointsVTbl table = {
    CPrngEnumConnectionPoints_QueryInterface,
    CPrngEnumConnectionPoints_AddRef,
    CPrngEnumConnectionPoints_Release,
    CPrngEnumConnectionPoints_Next,
    CPrngEnumConnectionPoints_Skip,
    CPrngEnumConnectionPoints_Reset,
    CPrngEnumConnectionPoints_Clone
};

int16_t createCPrngEnumConnectionPoints(IEcoMemoryAllocator1* mem, IEcoConnectionPoint* point, IEcoEnumConnectionPoints** out) {
    CPrngEnumConnectionPoints* e;
    if (!out) return ERR_ECO_POINTER;
    *out = 0;
    e = mem->pVTbl->Alloc(mem, sizeof(*e));
    if (!e) return ERR_ECO_OUTOFMEMORY;
    e->m_pVTblIECP = &table;
    e->m_cRef = 1;
    e->m_cIndex = 0;
    e->m_pIMem = mem;
    mem->pVTbl->AddRef(mem);
    e->point = point;
    point->pVTbl->AddRef(point);
    *out = (IEcoEnumConnectionPoints*)e;
    return 0;
}
