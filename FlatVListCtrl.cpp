// FlatVListCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "FlatVListCtrl.h"
#include "CatObj.h"
#include "StatObj.h"
#include "SeiteFormularPg1.h"
#include ".\flatvlistctrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


BOOL CFlatVListCtrl::bSortAscending;
EDataType  CFlatVListCtrl::SortType;
CString CFlatVListCtrl::SortColName;


/////////////////////////////////////////////////////////////////////////////
// CFlatVListCtrl

CFlatVListCtrl::CFlatVListCtrl()
{
	m_draw_type = NULL;
	pArray.SetSize(0,1024);

	m_iType = -1;
	m_iCol = -1;
	m_bAllowTT = FALSE;

}

CFlatVListCtrl::~CFlatVListCtrl()
{
}



BOOL CFlatVListCtrl::InitToolTips(int iTyp, int iCol) {
	m_iType = iTyp;	// Typ (Kunde, Händler, usw.)
	m_iCol = iCol;  // Spalte

	// Überprüfen, ob Spalte existiert
	LV_COLUMN colData;
	colData.mask = 0;
	m_bAllowTT = GetColumn(m_iCol, &colData);

	return m_bAllowTT;
}



BEGIN_MESSAGE_MAP(CFlatVListCtrl, CListCtrl)
	//{{AFX_MSG_MAP(CFlatVListCtrl)
	ON_NOTIFY_REFLECT(LVN_COLUMNCLICK, OnColumnClick)
	ON_NOTIFY_REFLECT(LVN_GETDISPINFO, OnGetdispinfo)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXT, 0, 0xFFFF, OnToolTipNeedText)
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTW, 0, 0xFFFF, OnToolTipNeedText)
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTA, 0, 0xFFFF, OnToolTipNeedText)
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFlatVListCtrl message handlers

int CFlatVListCtrl::m_draw_type_static = 0;

int CFlatVListCtrl::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	CListCtrl::OnCreate(lpCreateStruct);
	CHeaderCtrl *x= GetHeaderCtrl();
	m_wndFlatHeader.SubclassWindow(::GetDlgItem(m_hWnd,0));
	return 0;
}

BOOL CFlatVListCtrl::PreCreateWindow(CREATESTRUCT &cs) 
{
//	cs.style |= LVS_REPORT;
	return CListCtrl::PreCreateWindow(cs);
}

void CFlatVListCtrl::OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;


	// If clicked on already sorted column, reverse sort order
	if(pNMListView->iSubItem == m_wndFlatHeader.GetSortColumn(&bSortAscending))
		bSortAscending = !bSortAscending;
	else
        bSortAscending = TRUE;

	m_wndFlatHeader.SetSortColumn(pNMListView->iSubItem, bSortAscending);

	SortType = m_wndFlatHeader.m_arrayColumnTyp[pNMListView->iSubItem];

	HDITEM hdi;

	TCHAR  lpBuffer[256];

	hdi.mask = HDI_TEXT;
	hdi.pszText = lpBuffer;
	hdi.cchTextMax = 256;

	m_wndFlatHeader.GetItem(pNMListView->iSubItem, &hdi);

	SortColName = hdi.pszText;

	m_draw_type_static = m_draw_type;
	Sort();

	SetItemCount(pArray.GetSize() + 1);	//force redraw

	*pResult = 0;
}

int CFlatVListCtrl::GetSelIndex() {
	int iRes = GetNextItem(-1, LVNI_SELECTED);
	return iRes;
}

void CFlatVListCtrl::ReSortItems() {
	// Zuletzt durchgeführte Sortierung erneut durchführen
	Sort();
}

void CFlatVListCtrl::Sort(GENERICCOMPAREFN pfnCompare)
{
	CWaitCursor w;
	if ((m_draw_type == DRAW_USER) || (m_draw_type == DRAW_USER_SEARCH)) {
		CUserData ** prgstr = (CUserData**) pArray.GetData();
		qsort(prgstr,pArray.GetSize(),sizeof(CObject*),(GENERICCOMPAREFN)pfnCompare);
	} else if (m_draw_type == DRAW_ORDER) {
		COrderItem ** prgstr = (COrderItem**) pArray.GetData();
		qsort(prgstr,pArray.GetSize(),sizeof(CObject*),(GENERICCOMPAREFN)pfnCompare);
	} else if ((m_draw_type == DRAW_STATITEM) || (m_draw_type == DRAW_STATITEMORDER)) {
		CStatItem ** prgstr = (CStatItem**) pArray.GetData();
		qsort(prgstr,pArray.GetSize(),sizeof(CObject*),(GENERICCOMPAREFN)pfnCompare);
	} else if (m_draw_type == DRAW_STATITEMCUSTOMER) {
		CStatUser ** prgstr = (CStatUser**) pArray.GetData();
		qsort(prgstr,pArray.GetSize(),sizeof(CObject*),(GENERICCOMPAREFN)pfnCompare);
	} else if (m_draw_type == DRAW_STATITEMSEARCH) {
		CStatSearch ** prgstr = (CStatSearch**) pArray.GetData();
		qsort(prgstr,pArray.GetSize(),sizeof(CObject*),(GENERICCOMPAREFN)pfnCompare);
	}else if (m_draw_type == DRAW_STATITEMSEARCHNF) { //cru
		CStatSearch ** prgstr = (CStatSearch**) pArray.GetData();
		qsort(prgstr,pArray.GetSize(),sizeof(CObject*),(GENERICCOMPAREFN)pfnCompare);
	}else if (m_draw_type == DRAW_KIP) { 
		CKip ** prgstr = (CKip**) pArray.GetData();
		qsort(prgstr,pArray.GetSize(),sizeof(CObject*),(GENERICCOMPAREFN)pfnCompare);
	}
}
	


void CFlatVListCtrl::SetColumnType(int index, EDataType ctype) {
	m_wndFlatHeader.m_arrayColumnTyp.InsertAt(index,ctype);
}

void CFlatVListCtrl::set_draw_type (int type) {
	m_draw_type = type;
}
int CFlatVListCtrl::get_draw_type() {
	return m_draw_type;
}

//Windows is asking for the text to display, at item(iItemIndex), subitem(pItem->iSubItem)
void CFlatVListCtrl::OnGetdispinfo(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	HDITEM  aHeaderItem; 

	LV_ITEM* pItem= &(pDispInfo)->item;
	int index= pItem->iItem;

	*pResult = 0;

	if (m_draw_type == DRAW_ORDER) {
		COrderItem* porder;
		int i = pArray.GetSize();
		if (i == 0) return; //Array ist leer
		if (index >= i) return;

		porder = (COrderItem*) pArray[index]; 
		
		if(pItem->mask & LVIF_TEXT)
		{
			CString Name;
			aHeaderItem.mask = HDI_TEXT;
			aHeaderItem.cchTextMax = 256;
			aHeaderItem.pszText = Name.GetBuffer(256);
			m_wndFlatHeader.GetItem(pItem->iSubItem,&aHeaderItem);
			lstrcpyn(pItem->pszText, porder->GetDatabyName(Name), pItem->cchTextMax);
		}
		if(pItem->mask & LVIF_PARAM)
		{
			pItem->lParam = (long) porder;
		}

		if(pItem->mask & LVIF_IMAGE){
			//  Fill in the image information.
			if (porder->m_iNotifyType == AT_MESSAGE) {
				pItem->iImage = 21; // Message
			} else if (porder->m_iNotifyType == AT_MODIFY_CUSTOMER) {
				pItem->iImage = 22; // Message
			} else if (porder->m_iNotifyType == AT_CREATE_CUSTOMER) {
				pItem->iImage = 23; // Message
			} else {
				pItem->iImage = 12; // Bestellung
				if (porder->newone) pItem->iImage = 11; // neue Bestellung
			}
		}
	} else if ((m_draw_type == DRAW_USER) || (m_draw_type == DRAW_USER_SEARCH) ) {
		
		CUserData* puser;
		if (index) puser = (CUserData*) pArray[index-1]; //wegen neu Button
		
		if(pItem->mask & LVIF_TEXT)
		{
			if (index == 0) {
				if (pItem->iSubItem == 0) {
					switch (m_draw_type) {
					case DRAW_USER: 
						lstrcpyn(pItem->pszText,"Neuer Kunde", pItem->cchTextMax);
						break;
					case DRAW_USER_SEARCH: 
						lstrcpyn(pItem->pszText,"Neue Suche", pItem->cchTextMax);
						break;
					}
				}
			} else {
				int i = pArray.GetSize();
				if (i == 0) return; //Array ist leer

				CString Name;
				aHeaderItem.mask = HDI_TEXT;
				aHeaderItem.cchTextMax = 256;
				aHeaderItem.pszText = Name.GetBuffer(256);
				m_wndFlatHeader.GetItem(pItem->iSubItem,&aHeaderItem);

				CString output = puser->GetDatabyName(Name);
				if (Name == "Subcat") {
					CString strSubcats = "";
					for (int i = 0; i < puser->subcatids.GetCount(); i++) {
						CString tmp = "";
						tmp.Format("%d", puser->subcatids[i]);
						strSubcats += ((i > 0) ? ", " : "") + tmp;
					}
					if (strSubcats == "-1") { strSubcats = "<Händler-Standardkatalog>"; }
					output = strSubcats;
				}				
				
				lstrcpyn(pItem->pszText, output, pItem->cchTextMax);
			}
		}

		if(pItem->mask & LVIF_PARAM)
		{
			if (index) pItem->lParam = (long) puser;
		}

		if(pItem->mask & LVIF_IMAGE){
				//  Fill in the image information.
			if (index == 0) 
				pItem->iImage = 14; // neuer Eintrag
			else
				if (puser->cttype == CUserData::CT_NORMAL)
						pItem->iImage = 10;
				else if (puser->cttype == CUserData::CT_ONLINE) 
	 							pItem->iImage = 13;
				else if (puser->cttype == CUserData::CT_ADMIN) 
	 							pItem->iImage = 18;
				else if (puser->cttype == CUserData::CT_PROXY) 
	 							pItem->iImage = 19;

		}

	} else if (m_draw_type == DRAW_KIP) {
		CKip* pkip;
		if (index) pkip = (CKip*) pArray[index-1]; //wegen neu Button

		if(pItem->mask & LVIF_TEXT)
		{
			if (index == 0) {
				if (pItem->iSubItem == 0) {
					lstrcpyn(pItem->pszText,"Neuer KIP", pItem->cchTextMax);
				}
			} else {
				int i = pArray.GetSize();
				if (i == 0) return; //Array ist leer

				CString Name;
				aHeaderItem.mask = HDI_TEXT;
				aHeaderItem.cchTextMax = 256;
				aHeaderItem.pszText = Name.GetBuffer(256);
				m_wndFlatHeader.GetItem(pItem->iSubItem,&aHeaderItem);

				CKip* pkip;
				if (index) pkip = (CKip*) pArray[index-1]; //wegen neu Button
				CString output = pkip->GetDatabyName(Name);
				lstrcpyn(pItem->pszText, output, pItem->cchTextMax);
			}
		}
		if(pItem->mask & LVIF_PARAM)
		{
			if (index) pItem->lParam = (long) pkip;
		}

		if(pItem->mask & LVIF_IMAGE){
				//  Fill in the image information.
			if (index == 0) 
				pItem->iImage = 14; // neuer Eintrag
			else
				pItem->iImage = 10;
		}
	} else if (
			(m_draw_type == DRAW_STATITEM) || 
			(m_draw_type == DRAW_STATITEMORDER)
			) {
		CStatItem* psi;
		int i = pArray.GetSize();
		if (i == 0) return; //Array ist leer
		if (index >= i) return;

		psi = (CStatItem*) pArray[index]; 
		
		if(pItem->mask & LVIF_TEXT)
		{
			CString Name;
			aHeaderItem.mask = HDI_TEXT;
			aHeaderItem.cchTextMax = 256;
			aHeaderItem.pszText = Name.GetBuffer(256);
			m_wndFlatHeader.GetItem(pItem->iSubItem,&aHeaderItem);
			lstrcpyn(pItem->pszText, psi->GetDatabyName(Name), pItem->cchTextMax);
		}
		if(pItem->mask & LVIF_PARAM)
		{
			pItem->lParam = (long) psi;
		}

		if(pItem->mask & LVIF_IMAGE){
			pItem->iImage = 6; // Message
		}
	} else if (
			(m_draw_type == DRAW_STATITEMCUSTOMER)
			) {
		CStatUser* psi;
		int i = pArray.GetSize();
		if (i == 0) return; //Array ist leer
		if (index >= i) return;

		psi = (CStatUser*) pArray[index]; 
		
		if(pItem->mask & LVIF_TEXT)
		{
			CString Name;
			aHeaderItem.mask = HDI_TEXT;
			aHeaderItem.cchTextMax = 256;
			aHeaderItem.pszText = Name.GetBuffer(256);
			m_wndFlatHeader.GetItem(pItem->iSubItem,&aHeaderItem);
			lstrcpyn(pItem->pszText, psi->GetDatabyName(Name), pItem->cchTextMax);
		}
		if(pItem->mask & LVIF_PARAM)
		{
			pItem->lParam = (long) psi;
		}

		if(pItem->mask & LVIF_IMAGE){
			pItem->iImage = 6; // Message
		}
	} else if (
			(m_draw_type == DRAW_STATITEMSEARCH) || (m_draw_type == DRAW_STATITEMSEARCHNF) ) {
		CStatSearch* psi;
		int i = pArray.GetSize();
		if (i == 0) return; //Array ist leer
		if (index >= i) return;

		psi = (CStatSearch*) pArray[index]; 
		
		if(pItem->mask & LVIF_TEXT)
		{
			CString Name;
			aHeaderItem.mask = HDI_TEXT;
			aHeaderItem.cchTextMax = 256;
			aHeaderItem.pszText = Name.GetBuffer(256);
			m_wndFlatHeader.GetItem(pItem->iSubItem,&aHeaderItem);
			lstrcpyn(pItem->pszText, psi->GetDatabyName(Name), pItem->cchTextMax);
		}
		if(pItem->mask & LVIF_PARAM)
		{
			pItem->lParam = (long) psi;
		}

		if(pItem->mask & LVIF_IMAGE){
			pItem->iImage = 6; // Message
		}
	}

	*pResult = 0;
}

void CFlatVListCtrl::addItem(CObject *o, int nIndex) {
	if (nIndex > -1) {
		pArray.InsertAt(nIndex, o);
	} else {
		pArray.Add(o);
	}
}

void CFlatVListCtrl::redraw() {
	m_draw_type_static = 0;
	if ((m_draw_type == DRAW_USER) || (m_draw_type == DRAW_USER_SEARCH)|| (m_draw_type == DRAW_KIP))
		SetItemCount(pArray.GetSize() +1);
	else
		SetItemCount(pArray.GetSize());

	printItemCount();
}

long CFlatVListCtrl::GetItemData(int i) {
	if ((m_draw_type == DRAW_USER) || (m_draw_type == DRAW_USER_SEARCH) || (m_draw_type == DRAW_KIP)) {
		// erster Eintrag für NEU
		return (long) pArray[i-1];
	} else {
		return (long) pArray[i];
	}
}

void CFlatVListCtrl::insertItem(CObject *o, int i) {
	if ((m_draw_type == DRAW_USER) || (m_draw_type == DRAW_USER_SEARCH) || (m_draw_type == DRAW_KIP)) {
		// erster Eintrag für NEU
		pArray.InsertAt(i-1,o);
		SetItemCount(pArray.GetSize()+1);	//force redraw
	} else {
		pArray.InsertAt(i,o);
		SetItemCount(pArray.GetSize());	//force redraw
	};	
}

void CFlatVListCtrl::deleteItem(int i, BOOL redraw) {
	if ((m_draw_type == DRAW_USER) || (m_draw_type == DRAW_USER_SEARCH) || (m_draw_type == DRAW_KIP)) {
		// erster Eintrag für NEU
		DeleteItem(i-1);
		pArray.RemoveAt(i-1);
		if (redraw)	SetItemCount(pArray.GetSize() + 1);	//force redraw
	} else {
		DeleteItem(i);
		pArray.RemoveAt(i);
		if (redraw)	SetItemCount(pArray.GetSize());	//force redraw
	}
}

void CFlatVListCtrl::deleteAllItems() {
	pArray.RemoveAll();
	DeleteAllItems();
	redraw();	//force redraw
}


int CFlatVListCtrl::findItem(CObject *o) {
	int size = pArray.GetSize();
	for (int i=0; i < size; ++i) {
		if (pArray[i] == o) {
			if ((m_draw_type == DRAW_USER) || (m_draw_type == DRAW_USER_SEARCH) || (m_draw_type == DRAW_KIP)) {
			// erster Eintrag für NEU
				return (i + 1);
			} else {
				return i;
			}
		}
	}
	return -1;
}


int CFlatVListCtrl::Compare(const void* lParam1,const void* lParam2)
{
	int sOrder;
	if (bSortAscending) 
		sOrder = 1;
	else
		sOrder = -1;

	// declare typed buffers
	COleDateTime t1, t2;
	__time64_t i1,i2;

	if ((m_draw_type_static == DRAW_USER) || (m_draw_type_static == DRAW_USER_SEARCH) || (m_draw_type_static == DRAW_KIP)) {
		CUserData *x1 = *((CUserData **) (lParam1));
		CUserData *x2 = *((CUserData **) (lParam2));

		TRACE("%p;%p;\n", x1, x2);
	
		switch (SortType)
		{
		case  dtINT:
			return (atol(x1->GetDatabyName(SortColName)) - atol(x2->GetDatabyName(SortColName)))*sOrder;
		case  dtDEC:
			return (atof(x1->GetDatabyName(SortColName)) < atof(x2->GetDatabyName(SortColName)) ? -1 : 1)*sOrder;
		case  dtDATETIME:
			{
			i1 = x1->GetDataTimeValuebyName(SortColName); 
			i2 = x2->GetDataTimeValuebyName(SortColName);
			return (int)((i1 - i2) * sOrder);
			}
		case  dtDATE:
			{ 
				CString t1,t2;
				int p1,p2;
				t1 = x1->GetDatabyName(SortColName);
				t2 = x2->GetDatabyName(SortColName);
				p1= t1.Find(".");
				p2= t2.Find(".");
				int day1 = atoi(t1.Left(p1));
				int day2 = atoi(t2.Left(p2));
				p1= t1.Find(".");
				p2= t2.Find(".");
				t1 = t1.Right(t1.GetLength() - p1 - 1);
				t2 = t2.Right(t2.GetLength() - p2 - 1);
				int month1 = atoi(t1.Left(p1));
				int month2 = atoi(t2.Left(p2));
				t1 = t1.Right(t1.GetLength() - p1 - 1);
				t2 = t2.Right(t2.GetLength() - p2 - 1);
				int year1 = atoi(t1);
				int year2 = atoi(t2);
				if (year1 - year2) {
					return (year1 - year2) *sOrder;;
				}
				if (month1 - month2) {
					return (month1 - month2) *sOrder;;
				}
				return (day1 - day2) *sOrder;
			}

		case  dtSTRING: {
		//		CString a1 = x1->GetDatabyName(SortColName);
		//		CString a2 = x2->GetDatabyName(SortColName);
			int i = x1->GetDatabyName(SortColName).CompareNoCase(x2->GetDatabyName(SortColName))*sOrder;
			return i;
			}
		default:
			ASSERT("Error: attempt to sort a column without type.");
			return 0;
		}
	} else if (m_draw_type_static == DRAW_ORDER) {
		COrderItem *x1 = *((COrderItem **) (lParam1));
		COrderItem *x2 = *((COrderItem **) (lParam2));
	
		switch (SortType)
		{
		case  dtINT:
			return (atol(x1->GetDatabyName(SortColName)) - atol(x2->GetDatabyName(SortColName)))*sOrder;
		case  dtDEC:
			return (atof(x1->GetDatabyName(SortColName)) < atof(x2->GetDatabyName(SortColName)) ? -1 : 1)*sOrder;
		case  dtDATETIME:
			{
//			i1 = x1->GetDataTimeValuebyName(SortColName); 
//			i2 = x2->GetDataTimeValuebyName(SortColName);
//			return (int)((i1 - i2) * sOrder);
			}
		case  dtDATE:
			{ 
				CString t1,t2;
				int p1,p2;
				t1 = x1->GetDatabyName(SortColName);
				t2 = x2->GetDatabyName(SortColName);
				p1= t1.Find(".");
				p2= t2.Find(".");
				int day1 = atoi(t1.Left(p1));
				int day2 = atoi(t2.Left(p2));
				p1= t1.Find(".");
				p2= t2.Find(".");
				t1 = t1.Right(t1.GetLength() - p1 - 1);
				t2 = t2.Right(t2.GetLength() - p2 - 1);
				int month1 = atoi(t1.Left(p1));
				int month2 = atoi(t2.Left(p2));
				t1 = t1.Right(t1.GetLength() - p1 - 1);
				t2 = t2.Right(t2.GetLength() - p2 - 1);
				int year1 = atoi(t1);
				int year2 = atoi(t2);
				if (year1 - year2) {
					return (year1 - year2) *sOrder;;
				}
				if (month1 - month2) {
					return (month1 - month2) *sOrder;;
				}
				return (day1 - day2) *sOrder;
			}

		case  dtSTRING: {
		//		CString a1 = x1->GetDatabyName(SortColName);
		//		CString a2 = x2->GetDatabyName(SortColName);
			int i = x1->GetDatabyName(SortColName).CompareNoCase(x2->GetDatabyName(SortColName))*sOrder;
			return i;
			}
		default:
			ASSERT("Error: attempt to sort a column without type.");
			return 0;
		}
	} else if ((m_draw_type_static == DRAW_STATITEM) || (m_draw_type_static == DRAW_STATITEMORDER)) {
		CStatItem *x1 = *((CStatItem **) (lParam1));
		CStatItem *x2 = *((CStatItem **) (lParam2));
	
		switch (SortType)
		{
		case  dtINT:
			return (atol(x1->GetDatabyName(SortColName)) - atol(x2->GetDatabyName(SortColName)))*sOrder;
		case  dtDEC:
			return (atof(x1->GetDatabyName(SortColName)) < atof(x2->GetDatabyName(SortColName)) ? -1 : 1)*sOrder;
		case  dtDATETIME:
			{
				i1 = x1->GetDataTimeValuebyName(SortColName); 
				i2 = x2->GetDataTimeValuebyName(SortColName);
				return (int)((i1 - i2) * sOrder);
			}
		case  dtSTRING: {
			int i = x1->GetDatabyName(SortColName).CompareNoCase(x2->GetDatabyName(SortColName))*sOrder;
			return i;
			}
		default:
			ASSERT("Error: attempt to sort a column without type.");
			return 0;
		}
	} else if (m_draw_type_static == DRAW_STATITEMCUSTOMER) {
		CStatUser *x1 = *((CStatUser **) (lParam1));
		CStatUser *x2 = *((CStatUser **) (lParam2));
	
		switch (SortType)
		{
		case  dtINT:
			return (atol(x1->GetDatabyName(SortColName)) - atol(x2->GetDatabyName(SortColName)))*sOrder;
		case  dtDEC:
			return (atof(x1->GetDatabyName(SortColName)) < atof(x2->GetDatabyName(SortColName)) ? -1 : 1)*sOrder;
		case  dtDATETIME:
			{
				i1 = x1->GetDataTimeValuebyName(SortColName); 
				i2 = x2->GetDataTimeValuebyName(SortColName);
				return (int)((i1 - i2) * sOrder);
			}
		case  dtSTRING: {
			int i = x1->GetDatabyName(SortColName).CompareNoCase(x2->GetDatabyName(SortColName))*sOrder;
			return i;
			}
		default:
			ASSERT("Error: attempt to sort a column without type.");
			return 0;
		}
	} else if (m_draw_type_static == DRAW_STATITEMSEARCH) {
		CStatSearch *x1 = *((CStatSearch **) (lParam1));
		CStatSearch *x2 = *((CStatSearch **) (lParam2));
	
		switch (SortType)
		{
		case  dtINT:
			return (atol(x1->GetDatabyName(SortColName)) - atol(x2->GetDatabyName(SortColName)))*sOrder;
		case  dtDEC:
			return (atof(x1->GetDatabyName(SortColName)) < atof(x2->GetDatabyName(SortColName)) ? -1 : 1)*sOrder;
		case  dtDATETIME:
			{
				i1 = x1->GetDataTimeValuebyName(SortColName); 
				i2 = x2->GetDataTimeValuebyName(SortColName);
				return (int)((i1 - i2) * sOrder);
			}
		case  dtSTRING: {
			int i = x1->GetDatabyName(SortColName).CompareNoCase(x2->GetDatabyName(SortColName))*sOrder;
			return i;
			}
		default:
			ASSERT("Error: attempt to sort a column without type.");
			return 0;
		}
	} else if (m_draw_type_static == DRAW_STATITEMSEARCHNF) {
		CStatSearch *x1 = *((CStatSearch **) (lParam1));
		CStatSearch *x2 = *((CStatSearch **) (lParam2));
	
		switch (SortType)
		{
		case  dtINT:
			return (atol(x1->GetDatabyName(SortColName)) - atol(x2->GetDatabyName(SortColName)))*sOrder;
		case  dtDEC:
			return (atof(x1->GetDatabyName(SortColName)) < atof(x2->GetDatabyName(SortColName)) ? -1 : 1)*sOrder;
		case  dtDATETIME:
			{
				i1 = x1->GetDataTimeValuebyName(SortColName); 
				i2 = x2->GetDataTimeValuebyName(SortColName);
				return (int)((i1 - i2) * sOrder);
			}
		case  dtSTRING: {
			int i = x1->GetDatabyName(SortColName).CompareNoCase(x2->GetDatabyName(SortColName))*sOrder;
			return i;
			}
		default:
			ASSERT("Error: attempt to sort a column without type.");
			return 0;
		}
	}

	return 0;
}
void CFlatVListCtrl::OnSetFocus(CWnd* pOldWnd)
{
	CFlatListCtrlBase::OnSetFocus(pOldWnd);
}

void CFlatVListCtrl::OnKillFocus(CWnd* pNewWnd)
{
	CFlatListCtrlBase::OnKillFocus(pNewWnd);
}

BOOL CFlatVListCtrl::OnToolTipNeedText( UINT id, NMHDR * pNMHDR, LRESULT * pResult )
{
	// need to handle both ANSI and UNICODE versions of the message
	TOOLTIPTEXTA* pTTTA = (TOOLTIPTEXTA*)pNMHDR;
	TOOLTIPTEXTW* pTTTW = (TOOLTIPTEXTW*)pNMHDR;
	CString strTipText;
	UINT nID = pNMHDR->idFrom;

//	if( nID == 0 )	  	// Notification in NT from automatically
//		return FALSE;   	// created tooltip

//	int row = ((nID-1) >> 10) & 0x3fffff ;
//	int col = (nID-1) & 0x3ff;

//	CString str = GetItemText( row, m_iCol );
	

	strTipText = "";
	
/*	if (m_bAllowTT) {
		CString str = GetItemText(row, m_iCol);
		strTipText = FindTTData(str);
	}
*/
	::SendMessage(pNMHDR->hwndFrom, TTM_SETMAXTIPWIDTH, 0, 640);
	
#ifndef _UNICODE
	if (pNMHDR->code == TTN_NEEDTEXTA)
		lstrcpyn(pTTTA->szText, strTipText, 80);
	else
		_mbstowcsz(pTTTW->szText, strTipText, 80);
#else
	if (pNMHDR->code == TTN_NEEDTEXTA)
		_wcstombsz(pTTTA->szText, strTipText, 80);
	else
		lstrcpyn(pTTTW->szText, strTipText, 80);
#endif
	*pResult = 0;

	return TRUE;    // message was handled
}

void CFlatVListCtrl::PreSubclassWindow() 
{
	CListCtrl::PreSubclassWindow();
//	EnableToolTips(TRUE);
}
