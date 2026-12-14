/* Адаптация CROOTConnectionPoint.c. Copyright (c) 2016 Vladimir Bashev. All rights reserved. */
#include "IEcoInterfaceBus1.h"
#include "CPrngConnectionPoint.h"
#include "CPrngEnumConnections.h"

static int16_t ECOCALLMETHOD CPrngConnectionPoint_QueryInterface(struct IEcoConnectionPoint* me, const UGUID* riid, void** ppv) {
    CPrngConnectionPoint* pCMe = (CPrngConnectionPoint*)me;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }
    if (IsEqualUGUID(riid, &IID_IEcoConnectionPoint)) {
        *ppv = &pCMe->m_pVTblICP;
        pCMe->m_pVTblICP->AddRef((IEcoConnectionPoint*)pCMe);
    }
    else if (IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        *ppv = &pCMe->m_pVTblICP;
        pCMe->m_pVTblICP->AddRef((IEcoConnectionPoint*)pCMe);
    }
    else {
        *ppv = 0;
        return ERR_ECO_NOINTERFACE;
    }
    return 0;
}

static uint32_t ECOCALLMETHOD CPrngConnectionPoint_AddRef(struct IEcoConnectionPoint* me) {
    CPrngConnectionPoint* pCMe = (CPrngConnectionPoint*)me;
    if (me == 0) {
        return ERR_ECO_POINTER;
    }
    return pCMe->m_pICPC->pVTbl->AddRef(pCMe->m_pICPC);
}

static uint32_t ECOCALLMETHOD CPrngConnectionPoint_Release(struct IEcoConnectionPoint* me) {
    CPrngConnectionPoint* pCMe = (CPrngConnectionPoint*)me;
    if (me == 0) {
        return ERR_ECO_POINTER;
    }
    return pCMe->m_pICPC->pVTbl->Release(pCMe->m_pICPC);
}

static int16_t ECOCALLMETHOD CPrngConnectionPoint_GetConnectionInterface(struct IEcoConnectionPoint* me, UGUID *pIID) {
    CPrngConnectionPoint* pCMe = (CPrngConnectionPoint*)me;
    if (me == 0 || pIID == 0) {
        return ERR_ECO_POINTER;
    }
    *pIID = *pCMe->m_piid;
    return 0;
}

static int16_t ECOCALLMETHOD CPrngConnectionPoint_GetConnectionPointContainer(struct IEcoConnectionPoint* me, struct IEcoConnectionPointContainer **ppICPC) {
    CPrngConnectionPoint* pCMe = (CPrngConnectionPoint*)me;
    if (me == 0 || ppICPC == 0) {
        return ERR_ECO_POINTER;
    }
    *ppICPC = pCMe->m_pICPC;
    pCMe->m_pICPC->pVTbl->AddRef(pCMe->m_pICPC);
    return 0;
}

static int16_t ECOCALLMETHOD CPrngConnectionPoint_Advise(struct IEcoConnectionPoint* me, struct IEcoUnknown *pUnkSink, uint32_t *pcCookie) {
    CPrngConnectionPoint* pCMe = (CPrngConnectionPoint*)me;
    uint32_t count;
    int16_t result = 0;
    EcoConnectionData* pCD = 0;
    if (pcCookie) *pcCookie = 0;
    if (me == 0 || pUnkSink == 0 || pcCookie == 0) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->m_cNextCookie == (uint32_t)-1) return ERR_ECO_FAIL;
    pCD = (EcoConnectionData*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(EcoConnectionData));
    if (!pCD) return ERR_ECO_OUTOFMEMORY;
    pCD->pUnk = 0;
    result = pUnkSink->pVTbl->QueryInterface(pUnkSink, pCMe->m_piid, (void**)&pCD->pUnk);
    if (result == 0 && pCD->pUnk != 0) {
        count = pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList);
        pCMe->m_pSinkList->pVTbl->Add(pCMe->m_pSinkList, pCD);
        if (pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList) > count) {
            *pcCookie = pCD->cCookie = ++pCMe->m_cNextCookie;
            return 0;
        }
        pCD->pUnk->pVTbl->Release(pCD->pUnk);
        result = ERR_ECO_OUTOFMEMORY;
    }
    pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, pCD);
    return result ? result : ERR_ECO_NOINTERFACE;
}

static int16_t ECOCALLMETHOD CPrngConnectionPoint_Unadvise(struct IEcoConnectionPoint* me, uint32_t cCookie) {
    CPrngConnectionPoint* pCMe = (CPrngConnectionPoint*)me;
    EcoConnectionData* pCD = 0;
    IEcoUnknown* pSink = 0;
    uint32_t indx = 0;
    uint32_t count = 0;
    if (me == 0) {
        return ERR_ECO_POINTER;
    }
    count = pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList);
    for (indx = 0; indx < count; indx++) {
        pCD = (EcoConnectionData*)pCMe->m_pSinkList->pVTbl->Item(pCMe->m_pSinkList, indx);
        if (pCD->cCookie == cCookie) {
            pSink = pCD->pUnk;
            pCMe->m_pSinkList->pVTbl->RemoveAt(pCMe->m_pSinkList, indx);
            pSink->pVTbl->Release(pSink);
            pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, pCD);
            return 0;
        }
    }
    return ERR_ECO_INVALIDARG;
}

static int16_t ECOCALLMETHOD CPrngConnectionPoint_EnumConnections(struct IEcoConnectionPoint* me, struct IEcoEnumConnections **ppEnum) {
    CPrngConnectionPoint* pCMe = (CPrngConnectionPoint*)me;
    if (!me || !ppEnum) return ERR_ECO_POINTER;
    return createCPrngEnumConnections(pCMe->m_pIMem, pCMe->m_pSinkList, ppEnum);
}

static IEcoConnectionPointVTbl table = {
    CPrngConnectionPoint_QueryInterface,
    CPrngConnectionPoint_AddRef,
    CPrngConnectionPoint_Release,
    CPrngConnectionPoint_GetConnectionInterface,
    CPrngConnectionPoint_GetConnectionPointContainer,
    CPrngConnectionPoint_Advise,
    CPrngConnectionPoint_Unadvise,
    CPrngConnectionPoint_EnumConnections
};

/* Точка встроена в генератор и использует его аллокатор. */
void initCPrngConnectionPoint(CPrngConnectionPoint* pCMe, IEcoSystem1* system, IEcoMemoryAllocator1* mem,
                              IEcoConnectionPointContainer* pICPC, const UGUID* riid) {
    IEcoInterfaceBus1* pIBus = 0;
    pCMe->m_pVTblICP = &table;
    pCMe->m_pICPC = pICPC;
    pCMe->m_piid = riid;
    pCMe->m_pIMem = mem;
    if (system->pVTbl->QueryInterface(system, &IID_IEcoInterfaceBus1, (void**)&pIBus) == 0) {
        if (pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoList1, 0, &IID_IEcoList1, (void**)&pCMe->m_pSinkList))
            pCMe->m_pSinkList = 0;
        pIBus->pVTbl->Release(pIBus);
    }
}

void deleteCPrngConnectionPoint(CPrngConnectionPoint* pCMe) {
    IEcoList1* list = pCMe->m_pSinkList;
    uint32_t i, count;
    if (!list) return;
    pCMe->m_pSinkList = 0;
    count = list->pVTbl->Count(list);
    for (i = 0; i < count; ++i) {
        EcoConnectionData* cd = list->pVTbl->Item(list, i);
        cd->pUnk->pVTbl->Release(cd->pUnk);
        pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, cd);
    }
    list->pVTbl->Clear(list);
    list->pVTbl->Release(list);
}
