/* Адаптация CROOTEnumConnections.c. Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#include "CPrngEnumConnections.h"

static int16_t ECOCALLMETHOD CPrngEnumConnections_QueryInterface(IEcoEnumConnectionsPtr_t me, const UGUID* riid, void** ppv) {
    if (!me || !riid || !ppv) return ERR_ECO_POINTER;
    if (IsEqualUGUID(riid, &IID_IEcoUnknown) || IsEqualUGUID(riid, &IID_IEcoEnumConnections)) {
        *ppv = me;
    }
    else {
        *ppv = 0;
        return ERR_ECO_NOINTERFACE;
    }
    me->pVTbl->AddRef(me);
    return 0;
}

static uint32_t ECOCALLMETHOD CPrngEnumConnections_AddRef(IEcoEnumConnectionsPtr_t me) {
    CPrngEnumConnections* pCMe = (CPrngEnumConnections*)me;
    return ++pCMe->m_cRef;
}

static uint32_t ECOCALLMETHOD CPrngEnumConnections_Release(IEcoEnumConnectionsPtr_t me) {
    CPrngEnumConnections* pCMe = (CPrngEnumConnections*)me;
    IEcoMemoryAllocator1* mem = pCMe->m_pIMem;
    if (--pCMe->m_cRef) return pCMe->m_cRef;
    while (pCMe->count) {
        IEcoUnknown* sink = pCMe->data[--pCMe->count].pUnk;
        sink->pVTbl->Release(sink);
    }
    mem->pVTbl->Free(mem, pCMe);
    mem->pVTbl->Release(mem);
    return 0;
}

static int16_t ECOCALLMETHOD CPrngEnumConnections_Next(IEcoEnumConnectionsPtr_t me, uint32_t cConnections, struct EcoConnectionData *rgcd, uint32_t *pcFetched) {
    CPrngEnumConnections* pCMe = (CPrngEnumConnections*)me;
    uint32_t count = 0;
    if (!me || !rgcd || (!pcFetched && cConnections > 1)) return ERR_ECO_POINTER;
    while (pCMe->m_cIndex < pCMe->count && count < cConnections) {
        rgcd[count] = pCMe->data[pCMe->m_cIndex];
        rgcd[count].pUnk->pVTbl->AddRef(rgcd[count].pUnk);
        ++count;
        ++pCMe->m_cIndex;
    }
    if (pcFetched) *pcFetched = count;
    return count == cConnections ? 0 : -1;
}

static int16_t ECOCALLMETHOD CPrngEnumConnections_Skip(IEcoEnumConnectionsPtr_t me, uint32_t cConnections) {
    CPrngEnumConnections* pCMe = (CPrngEnumConnections*)me;
    uint32_t left;
    if (!me) return ERR_ECO_POINTER;
    left = pCMe->count - pCMe->m_cIndex;
    pCMe->m_cIndex += cConnections < left ? cConnections : left;
    return cConnections <= left ? 0 : -1;
}

static int16_t ECOCALLMETHOD CPrngEnumConnections_Reset(IEcoEnumConnectionsPtr_t me) {
    CPrngEnumConnections* pCMe = (CPrngEnumConnections*)me;
    if (!me) return ERR_ECO_POINTER;
    pCMe->m_cIndex = 0;
    return 0;
}

static int16_t snapshot(IEcoMemoryAllocator1*, IEcoList1*, CPrngEnumConnections*, IEcoEnumConnections**);

static int16_t ECOCALLMETHOD CPrngEnumConnections_Clone(IEcoEnumConnectionsPtr_t me, struct IEcoEnumConnections **ppEnum) {
    CPrngEnumConnections* pCMe = (CPrngEnumConnections*)me;
    if (!me || !ppEnum) return ERR_ECO_POINTER;
    return snapshot(pCMe->m_pIMem, 0, pCMe, ppEnum);
}

static IEcoEnumConnectionsVTbl table = {
    CPrngEnumConnections_QueryInterface,
    CPrngEnumConnections_AddRef,
    CPrngEnumConnections_Release,
    CPrngEnumConnections_Next,
    CPrngEnumConnections_Skip,
    CPrngEnumConnections_Reset,
    CPrngEnumConnections_Clone
};

int16_t createCPrngEnumConnections(IEcoMemoryAllocator1* mem, IEcoList1* list, IEcoEnumConnections** out) {
    return snapshot(mem, list, 0, out);
}

/* Одно выделение для перечислителя и всех записей. Clone сохраняет позицию. */
static int16_t snapshot(IEcoMemoryAllocator1* mem, IEcoList1* list, CPrngEnumConnections* src,
                        IEcoEnumConnections** out) {
    CPrngEnumConnections* e;
    uint32_t i, n = src ? src->count : list->pVTbl->Count(list);
    if (!out) return ERR_ECO_POINTER;
    *out = 0;
    if (n > ((uint32_t)-1 - sizeof(*e)) / sizeof(EcoConnectionData)) return ERR_ECO_OUTOFMEMORY;
    e = mem->pVTbl->Alloc(mem, sizeof(*e) + n * sizeof(EcoConnectionData));
    if (!e) return ERR_ECO_OUTOFMEMORY;
    e->m_pVTblIEC = &table;
    e->m_cRef = 1;
    e->m_cIndex = src ? src->m_cIndex : 0;
    e->m_pIMem = mem;
    mem->pVTbl->AddRef(mem);
    e->count = n;
    e->data = (EcoConnectionData*)(e + 1);
    for (i = 0; i < n; ++i) {
        EcoConnectionData* cd = src ? &src->data[i] : list->pVTbl->Item(list, i);
        e->data[i] = *cd;
        cd->pUnk->pVTbl->AddRef(cd->pUnk);
    }
    *out = (IEcoEnumConnections*)e;
    return 0;
}
