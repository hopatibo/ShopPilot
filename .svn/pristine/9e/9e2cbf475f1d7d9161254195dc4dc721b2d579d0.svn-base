#include "stdafx.h"
#include ".\istoolauftrlistview_kunde.h"
#include "resource.h"

#include "catobj.h"
#include "statobj.h"
#include "mainfrm.h"
#include "istoolrvorder.h"

IMPLEMENT_DYNCREATE(CIstoolAuftrListView_Kunde, CIstoolAuftrListView)

CIstoolAuftrListView_Kunde::CIstoolAuftrListView_Kunde(void)
{
}

CIstoolAuftrListView_Kunde::~CIstoolAuftrListView_Kunde(void)
{
}
BEGIN_MESSAGE_MAP(CIstoolAuftrListView_Kunde, CIstoolAuftrListView)
	ON_WM_CREATE()
	ON_NOTIFY(LVN_ITEMCHANGED, IDS_AUFTR_LV, OnSelchangeAuftrag)
END_MESSAGE_MAP()

int CIstoolAuftrListView_Kunde::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CIstoolAuftrListView::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect r = CRect(lpCreateStruct->x, lpCreateStruct->y, lpCreateStruct->x + lpCreateStruct->cx,
		lpCreateStruct->y + lpCreateStruct->cy);
	
	return 0;
}

void CIstoolAuftrListView_Kunde::OnSelchangeAuftrag(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	if (LVCHANGED) {
		COrderItem *oi = (COrderItem*) m_AuftrList.GetItemData(pNMListView->iItem);
		if (oi) {
			if (oi->IsKindOf(RUNTIME_CLASS(COrderItem))) {
				*pResult = 0;
				pMFRAME->SwitchViews(MF_VIEW_RIGHTVIEWORDER);
				CIstoolRVOrder* pView = (CIstoolRVOrder*) pMFRAME->GetView(MF_VIEW_RIGHTVIEWORDER);
				if (pView) {
					*pResult = 0;
					pView->UpdatePropSheet(oi, pNMListView->iItem, EDIT_ITEM_OK, NULL, &m_AuftrList);
				}
			}
		}
	}	
	*pResult = 0;
}
