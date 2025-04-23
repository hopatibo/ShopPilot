/ FlatListCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "FlatListCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

////////////////////////////////////////////////////////////////////////  
/////
// CSortClass


CSortClass::CSortClass(CListCtrl * _pWnd, const int _iCol, BOOL _IgnoreFirst = FALSE)
{
	pWnd = _pWnd;
	IgnoreFirst = _IgnoreFirst;
	ASSERT(pWnd);
	int max = pWnd->GetItemCount();
	DWORD dw;
	CString txt;
	
	// replace Item data with pointer to CSortItem structure
	for (int t = 0; t < max; t++)
	{
		dw = pWnd->GetItemData(t); // save current data to restore it later
		txt = pWnd->GetItemText(t, _iCol);
		BOOL first;  if (t==0) first=TRUE; else  first= FALSE;
		pWnd->SetItemData(t, (DWORD) new CSortItem(first, dw, txt));
	}
}

CSortClass::~CSortClass()
{
	ASSERT(pWnd);
	int max = pWnd->GetItemCount();
	CSortItem * pItem;
	for (int t = 0; t < max; t++)
	{
		pItem = (CSortItem *) pWnd->GetItemData(t);
		ASSERT(pItem);
		pWnd->SetItemData(t, pItem->dw);
		delete pItem;
	}
}

void CSortClass::Sort(BOOL _bAsc, EDataType _dtype)
{
	long lParamSort = _dtype;
	
	// if lParamSort positive - ascending sort order, negative - descending
	if (!_bAsc)
		lParamSort *= -1; 
	
	pWnd->SortItems(Compare, lParamSort);
}

BOOL CSortClass::IgnoreFirst;

int CALLBACK CSortClass::Compare(LPARAM lParam1, LPARAM lParam2, LPARAM 
								 lParamSort)
{
	CSortItem * item1 = (CSortItem *) lParam1;
	CSortItem * item2 = (CSortItem *) lParam2;
	ASSERT(item1 && item2);
	
	// restore data type and sort order from lParamSort
	// if lParamSort positive - ascending sort order, negative - descending
	short   sOrder = lParamSort < 0 ? -1 : 1; 
	EDataType dType  = (EDataType) (lParamSort * sOrder); // get rid of sign
	
	// declare typed buffers
	COleDateTime t1, t2;
	if (IgnoreFirst) {
		if (item1->first) return  -1; // erstes Element nicht sortieren
		if (item2->first) return   1; // erstes Element nicht sortieren
	}	
	switch (dType)
	{
	case  dtINT:
		return (atol(item1->txt) - atol(item2->txt))*sOrder;
	case  dtDEC:
		return (atof(item1->txt) < atof(item2->txt) ? -1 : 1)*sOrder;
	case  dtDATETIME:
		if (t1.ParseDateTime(item1->txt) 
			&& t2.ParseDateTime(item2->txt))
			return (t1 < t2 ? -1 : 1 )*sOrder;
		else
			return 0;
	case  dtDATE:
		{ 
			CString x1,x2;
			int p1,p2;
			x1 = item1->txt;
			x2 = item2->txt;
			p1= x1.Find(".");
			p2= x2.Find(".");
			int day1 = atoi(x1.Left(p1));
			int day2 = atoi(x2.Left(p2));
			p1= x1.Find(".");
			p2= x2.Find(".");
			x1 = x1.Right(x1.GetLength() - p1 - 1);
			x2 = x2.Right(x2.GetLength() - p2 - 1);
			int month1 = atoi(x1.Left(p1));
			int month2 = atoi(x2.Left(p2));
			x1 = x1.Right(x1.GetLength() - p1 - 1);
			x2 = x2.Right(x2.GetLength() - p2 - 1);
			int year1 = atoi(x1);
			int year2 = atoi(x2);
			if (year1 - year2) {
				return (year1 - year2) *sOrder;;
			}
			if (month1 - month2) {
				return (month1 - month2) *sOrder;;
			}
			return (day1 - day2) *sOrder;
		}

	case  dtSTRING:
		return item1->txt.CompareNoCase(item2->txt)*sOrder;
		
	default:
		ASSERT("Error: attempt to sort a column without type.");
		return 0;
	}
}


CSortClass::CSortItem::CSortItem(const BOOL _first, const DWORD _dw, const CString & _txt)
{
	dw  = _dw;
	txt = _txt;
	first = _first;
}

/////////////////////////////////////////////////////////////////////////////
// CFlatListCtrl

CFlatListCtrl::CFlatListCtrl()
{
	IgnoreFirst = FALSE;
	m_iType = -1;
	m_iCol = -1;
	m_bAllowTT = FALSE;
}

BOOL CFlatListCtrl::InitToolTips(int iTyp, int iCol) {
	m_iType = iTyp;	// Typ (Kunde, Händler, usw.)
	m_iCol = iCol;  // Spalte

	// Überprüfen, ob Spalte existiert
	LV_COLUMN colData;
	colData.mask = 0;
	m_bAllowTT = GetColumn(m_iCol, &colData);

	return m_bAllowTT;
}

CFlatListCtrl::~CFlatListCtrl()
{
}

BEGIN_MESSAGE_MAP(CFlatListCtrl, CListCtrl)
	//{{AFX_MSG_MAP(CFlatListCtrl)
	ON_NOTIFY_REFLECT(LVN_COLUMNCLICK, OnColumnClick)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXT, 0, 0xFFFF, OnToolTipNeedText)
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTW, 0, 0xFFFF, OnToolTipNeedText)
	ON_NOTIFY_EX_RANGE(TTN_NEEDTEXTA, 0, 0xFFFF, OnToolTipNeedText)
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFlatListCtrl message handlers

int CFlatListCtrl::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	CListCtrl::OnCreate(lpCreateStruct);
	CHeaderCtrl *x= GetHeaderCtrl();
	m_wndFlatHeader.SubclassWindow(::GetDlgItem(m_hWnd,0));
	return 0;
}

BOOL CFlatListCtrl::PreCreateWindow(CREATESTRUCT &cs) 
{
//	cs.style |= LVS_REPORT;
	return CListCtrl::PreCreateWindow(cs);
}

void CFlatListCtrl::OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	BOOL bSortAscending;

	// If clicked on already sorted column, reverse sort order
	if(pNMListView->iSubItem == m_wndFlatHeader.GetSortColumn(&bSortAscending))
		bSortAscending = !bSortAscending;
	else
        bSortAscending = TRUE;

	m_wndFlatHeader.SetSortColumn(pNMListView->iSubItem, bSortAscending);

	ReSortItems();

	*pResult = 0;
}

void CFlatListCtrl::ReSortItems() {
	BOOL bSortAscending;
	int nCol = m_wndFlatHeader.GetSortColumn(&bSortAscending);

	if (nCol < 0 || nCol >= m_wndFlatHeader.GetItemCount()) {
		return;
	}

	// Do some sort of sorting...
	CSortClass csc(this,nCol,IgnoreFirst);
	csc.Sort((bSortAscending == TRUE),m_wndFlatHeader.m_arrayColumnTyp[nCol]);
}

void CFlatListCtrl::SetColumnType(int index, EDataType ctype) {
	m_wndFlatHeader.m_arrayColumnTyp[index] = ctype;
}

int CFlatListCtrl::OnToolHitTest(CPoint point, TOOLINFO * pTI) const
{
	int row, col;

	if ((m_iType < 0) || (m_iCol < 0)) return -1;

	RECT cellrect;
	row = CellRectFromPoint(point, &cellrect, &col );

	if ( row == -1 ) 
		return -1;

	pTI->hwnd = m_hWnd;
	pTI->uId = (UINT)((row<<10)+(col&0x3ff)+1);
	pTI->uFlags   |= TTF_ALWAYSTIP | TTF_SUBCLASS;
	pTI->lpszText = LPSTR_TEXTCALLBACK;

	pTI->rect = cellrect;

	return pTI->uId;
}

// CellRectFromPoint	- Determine the row, col and bounding rect of a cell
// Returns		- row index on success, -1 otherwise
// point		- point to be tested.
// cellrect		- to hold the bounding rect
// col			- to hold the column index
int CFlatListCtrl::CellRectFromPoint(CPoint & point, RECT * cellrect, int * col) const
{
	int colnum;

	// Make sure that the ListView is in LVS_REPORT
	if( (GetWindowLong(m_hWnd, GWL_STYLE) & LVS_TYPEMASK) != LVS_REPORT )
		return -1;

	// Get the top and bottom row visible
	int row = GetTopIndex();
	int bottom = row + GetCountPerPage();
	if( bottom > GetItemCount() )
		bottom = GetItemCount();
	
	// Get the number of columns
	CHeaderCtrl* pHeader = (CHeaderCtrl*)GetDlgItem(0);
	int nColumnCount = pHeader->GetItemCount();

	// Loop through the visible rows
	for( ;row <=bottom;row++)
	{
		// Get bounding rect of item and check whether point falls in it.
		CRect rect;
		GetItemRect( row, &rect, LVIR_BOUNDS );
		if( rect.PtInRect(point) )
		{
			// Now find the column
			for( colnum = 0; colnum < nColumnCount; colnum++ )
			{
				int colwidth = GetColumnWidth(colnum);
				if( point.x >= rect.left 
					&& point.x <= (rect.left + colwidth ) )
				{
					RECT rectClient;
					GetClientRect( &rectClient );
					if( col ) *col = colnum;
					rect.right = rect.left + colwidth;

					// Make sure that the right extent does not exceed
					// the client area
					if( rect.right > rectClient.right ) 
						rect.right = rectClient.right;
					*cellrect = rect;
					return row;
				}
				rect.left += colwidth;
			}
		}
	}
	return -1;
}

BOOL CFlatListCtrl::OnToolTipNeedText( UINT id, NMHDR * pNMHDR, LRESULT * pResult )
{
	// need to handle both ANSI and UNICODE versions of the message
	TOOLTIPTEXTA* pTTTA = (TOOLTIPTEXTA*)pNMHDR;
	TOOLTIPTEXTW* pTTTW = (TOOLTIPTEXTW*)pNMHDR;
	CString strTipText;
	UINT nID = pNMHDR->idFrom;

	if( nID == 0 )	  	// Notification in NT from automatically
		return FALSE;   	// created tooltip

	int row = ((nID-1) >> 10) & 0x3fffff ;
	int col = (nID-1) & 0x3ff;

	CString str = GetItemText( row, m_iCol );
	

	strTipText = "";
	
	if (m_bAllowTT) {
		CString str = GetItemText(row, m_iCol);
		strTipText = FindTTData(str);
	}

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

#ifndef _MVIEW_
#include "istool.h"
#include "istoolmview.h"
#include "CatObj.h"
#include "istooldoc.h"
#include ".\flatlistctrl.h"
#define _MVIEW_
#endif
CString CFlatListCtrl::FindTTData(CString toSearch) {
	CString res = "";

	if ((toSearch.IsEmpty()) || (m_iType < 0)) return "";

	switch (m_iType) {
	case TT_KUNDEN: {				// KUNDEN
			CUserData* pu;
			CIstoolDoc *pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
			POSITION pos = pdoc->myuserlist.GetHeadPosition();
			while (pos) {
				pu = pdoc->myuserlist.GetAt(pos);
				if (toSearch == (CString)pu->GetIdNr()) {
					res = (CString)toSearch + ":\n" + pu->firma + "\n" + \
						pu->Getname() + ", " + pu->Getvorname();
					break;
				}
				pdoc->myuserlist.GetNext(pos);
			}
			break;
		}
	default: {
			res = "";
		}
	}

	

	return res;
}

void CFlatListCtrl::PreSubclassWindow() 
{
	CListCtrl::PreSubclassWindow();

	EnableToolTips(TRUE);
}


BOOL CFlatListCtrl::PreTranslateMessage(MSG* pMsg) 
{	
/*	switch (pMsg->message) {
	case WM_MOUSEMOVE: break;
	case WM_LBUTTONDOWN:
		TRACE("********* CFlatListCtrl LBUTTONDOWN ********\n");
		break;
	case WM_LBUTTONUP:
		TRACE("********* CFlatListCtrl LBUTTONUP ********\n");
		break;
	}*/
	return CListCtrl::PreTranslateMessage(pMsg);
}

int CFlatListCtrl::GetSelIndex() {
	int iRes = GetNextItem(-1, LVNI_SELECTED);

	return iRes;
}
void CFlatListCtrl::OnSetFocus(CWnd* pOldWnd)
{
	CFlatListCtrlBase::OnSetFocus(pOldWnd);
}

void CFlatListCtrl::OnKillFocus(CWnd* pNewWnd)
{
	CFlatListCtrlBase::OnKillFocus(pNewWnd);
}
