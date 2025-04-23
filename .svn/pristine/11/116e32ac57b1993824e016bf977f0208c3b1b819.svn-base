// MultiEditListCtrl.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include ".\multieditlistctrl.h"

/////////////////////////////////////////////////////////////////////////////
// CLVEdit

BEGIN_MESSAGE_MAP(CLVEdit, CEdit)
	//{{AFX_MSG_MAP(CLVEdit)
	ON_WM_WINDOWPOSCHANGING()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CLVEdit::OnWindowPosChanging(WINDOWPOS FAR* lpwndpos) 
{
	lpwndpos->x=m_x;
	lpwndpos->y=m_y;
	CEdit::OnWindowPosChanging(lpwndpos);
}


// CMultiEditListCtrl

IMPLEMENT_DYNAMIC(CMultiEditListCtrl, CListCtrl)
CMultiEditListCtrl::CMultiEditListCtrl()
{
	m_cx=0;
	m_nEdit=-1;
}

CMultiEditListCtrl::~CMultiEditListCtrl()
{
}


BEGIN_MESSAGE_MAP(CMultiEditListCtrl, CListCtrl)
	ON_NOTIFY_REFLECT(LVN_BEGINLABELEDIT, OnLvnBeginlabeledit)
	ON_NOTIFY_REFLECT(LVN_ENDLABELEDIT, OnLvnEndlabeledit)
	ON_NOTIFY_REFLECT(NM_DBLCLK, OnNMDblclk)
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CMultiEditListCtrl-Meldungshandler

#define OFFSET_FIRST	2
#define OFFSET_OTHER	6
void CMultiEditListCtrl::OnLvnBeginlabeledit(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	*pResult=1;
	
	CPoint posMouse;
	GetCursorPos(&posMouse);
	ScreenToClient(&posMouse);

	LV_COLUMN lvc;
	lvc.mask=LVCF_WIDTH;

	CRect rcItem;
	GetItemRect(pDispInfo->item.iItem,rcItem,LVIR_LABEL);

	if(rcItem.PtInRect(posMouse))
		m_nEdit=0;	

	int nCol=1;
	while(m_nEdit==-1 && GetColumn(nCol,&lvc))
	{	
		rcItem.left=rcItem.right;
		rcItem.right+=lvc.cx;

		if(rcItem.PtInRect(posMouse))
			m_nEdit=nCol;	

		nCol++;	
	}

	if(m_nEdit==-1)
		return;
			
	CEdit* pEdit = this->GetEditControl();
	//HWND hWnd=(HWND)SendMessage(LVM_GETEDITCONTROL);
	//ASSERT(hWnd!=NULL);
	//VERIFY(m_LVEdit.SubclassWindow(hWnd));
	VERIFY(m_LVEdit.SubclassWindow(pEdit->m_hWnd));

	m_LVEdit.m_x=rcItem.left;
	m_LVEdit.m_y=rcItem.top-1;

	m_LVEdit.SetWindowText(GetItemText(pDispInfo->item.iItem,m_nEdit));

	this->RedrawItems(pDispInfo->item.iItem,pDispInfo->item.iItem);

	*pResult=0;
}

void CMultiEditListCtrl::OnLvnEndlabeledit(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	CString sEdit=pDispInfo->item.pszText;

	if(!sEdit.IsEmpty())
	{
		SetItemText(pDispInfo->item.iItem, m_nEdit, sEdit);
	}

	m_nEdit=-1;

	VERIFY(m_LVEdit.UnsubclassWindow()!=NULL);

	SetItemState(pDispInfo->item.iItem,0,LVNI_FOCUSED|LVNI_SELECTED);

	*pResult = 0;
}
void CMultiEditListCtrl::OnNMDblclk(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	if (m_nEdit != -1) { OnLvnEndlabeledit(pNMHDR, pResult); }
	
	CPoint posMouse;
	GetCursorPos(&posMouse);
	ScreenToClient(&posMouse);

	LVHITTESTINFO lvhti;
	lvhti.pt = posMouse;
	SubItemHitTest(&lvhti);

	if (lvhti.iItem > -1) {
		EditLabel(lvhti.iItem);
	}
	
	*pResult = 0;
}

LPCTSTR CMultiEditListCtrl::MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen)
{
	static _TCHAR szLVStaticTemp[1024];

	static const _TCHAR szThreeDots[]=_T("...");

	int nStringLen=lstrlen(lpszLong);

	if(nStringLen==0 || pDC->GetTextExtent(lpszLong,nStringLen).cx<=nColumnLen)
		return(lpszLong);

	lstrcpy(szLVStaticTemp,lpszLong);
	int nAddLen=pDC->GetTextExtent(szThreeDots,sizeof(szThreeDots)).cx;

	for(int i=nStringLen-1; i>0; i--)
	{
		szLVStaticTemp[i]=0;
		if(pDC->GetTextExtent(szLVStaticTemp,i).cx+nAddLen<=nColumnLen)
			break;
	}

	lstrcat(szLVStaticTemp,szThreeDots);

	return(szLVStaticTemp);
}



void CMultiEditListCtrl::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
	int nItem=lpDIS->itemID;

	CDC* pDC=CDC::FromHandle(lpDIS->hDC);
		
	CRect rcAllLabels;
	GetItemRect(nItem,rcAllLabels,LVIR_BOUNDS);

	CRect rcItem;
	GetItemRect(nItem,rcItem,LVIR_LABEL);

	rcAllLabels.left=rcItem.left;
	if(rcAllLabels.right<m_cx)
		rcAllLabels.right=m_cx-2;

	LV_ITEM lvi;
	lvi.mask=LVIF_STATE;
	lvi.iItem=nItem;
	lvi.iSubItem=0;
	lvi.stateMask=0xFFFF;		
	GetItem(&lvi);

	BOOL bFocus=(GetFocus()==this);
	BOOL bSelected=(lvi.state&LVIS_SELECTED && 
						(GetStyle()&LVS_SHOWSELALWAYS));						 
	bSelected=bSelected||(lvi.state&LVIS_DROPHILITED);

	int nOldDCMode=pDC->SaveDC();

	if(bSelected && m_nEdit==-1)
	{	
		pDC->SetBkColor(::GetSysColor(COLOR_HIGHLIGHT));
		pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		pDC->FillRect(rcAllLabels,&CBrush(::GetSysColor(COLOR_HIGHLIGHT)));
	}
	else
	{	
		pDC->SetBkColor(::GetSysColor(COLOR_WINDOW));
		pDC->SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));
		pDC->FillRect(rcAllLabels,&CBrush(::GetSysColor(COLOR_WINDOW)));
	}
	
	UINT nJustify=DT_LEFT;
	UINT nFormat=DT_SINGLELINE|DT_NOPREFIX|DT_VCENTER;

	CString sText;

	if(m_nEdit!=0)
	{
		sText=MakeShortString(pDC,GetItemText(nItem,0),rcItem.Width());
		pDC->DrawText(sText,-1,&rcItem,nFormat|nJustify);
	}

	rcItem.left+=OFFSET_FIRST;
	rcItem.right-=OFFSET_FIRST;

	LV_COLUMN lvc;
	lvc.mask=LVCF_FMT|LVCF_WIDTH;

	for(int nCol=1; GetColumn(nCol,&lvc); nCol++)
	{
		switch(lvc.fmt&LVCFMT_JUSTIFYMASK)
		{
			case LVCFMT_RIGHT:
				nJustify=DT_RIGHT;
				break;
			case LVCFMT_CENTER:
				nJustify=DT_CENTER;
				break;
			default:
				nJustify=DT_LEFT;
				break;
		}

		rcItem.left=rcItem.right;
		rcItem.right+=lvc.cx;

		rcItem.left+=OFFSET_OTHER;
		rcItem.right-=OFFSET_OTHER;

		if(m_nEdit!=nCol)
		{	
			sText=MakeShortString(pDC,GetItemText(nItem,nCol),rcItem.Width());
			pDC->DrawText(sText,-1,&rcItem,nFormat|nJustify);
		}

		rcItem.right+=OFFSET_OTHER;
	}
	
	if(lvi.state&LVIS_FOCUSED && bFocus)
		pDC->DrawFocusRect(rcAllLabels);

	pDC->RestoreDC(nOldDCMode);
}
