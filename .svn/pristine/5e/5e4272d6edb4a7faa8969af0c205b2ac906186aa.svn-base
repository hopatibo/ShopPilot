/////////////////////////////////////////////////////////////////////////////
// This ListCtrlDemo is done by Marlon Tang. You can distribute,
// EXCEPT: don't remove Vpe name from the source or
// documentation (don't take credit for Vpe work), mark your changes (don't
// get me blamed for your possible bugs), don't alter or remove this
// notice.

// No warrantee of any kind, express or implied, is included with this
// software; use at your own risk, responsibility for damages (if any) to
// anyone resulting from the use of this software rests entirely with the
// user.
//
// Please send bug reports, bug fixes, enhancements, requests, etc., and
// Fell free to e-mail me at marlont@worldnet.att.net
//
// Special thanks for Matt Gullett to give me this idea
//
/////////////////////////////////////////////////////////////////////////////

// VpeListCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "filedialogs.h"
#include "VpeListCtrl.h"
#include ".\vpelistctrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CVpeListCtrl

CVpeListCtrl::CVpeListCtrl()
{
	m_VpeEdit = NULL;
	m_VpeComBoBox	 = NULL;
	m_VpeDateTimeCtrl= NULL;
	m_VpeLongEditCtrl = NULL;
	
	CDC_Created		 = false;
	m_pModifiedFlag	= NULL;

	CBitmap			VpeBitmap;
	VpeBitmap.LoadBitmap(IDB_VPEBITMAP);
    m_Bitmap_DC.CreateCompatibleDC(NULL);            
	m_pBitmap	= m_Bitmap_DC.SelectObject(&VpeBitmap);
	VpeBitmap.DeleteObject();
	CDC_Created		= true;
}

void CVpeListCtrl::SetModifiedFlag(BOOL* pModifiedFlag) {
	m_pModifiedFlag = pModifiedFlag;
}

CVpeListCtrl::~CVpeListCtrl()
{
	if (m_VpeEdit)
		delete m_VpeEdit;
	if (m_VpeComBoBox)
		delete m_VpeComBoBox;
	if (m_VpeDateTimeCtrl)
		delete m_VpeDateTimeCtrl;
	if (m_VpeLongEditCtrl)
		delete m_VpeLongEditCtrl;

	if (CDC_Created) {
		m_Bitmap_DC.SelectObject(m_pBitmap);
		m_Bitmap_DC.DeleteDC();
	}
}

BEGIN_MESSAGE_MAP(CVpeListCtrl, CListCtrl)
	//{{AFX_MSG_MAP(CVpeListCtrl)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_USER_MESSAGE_NOTIFY,	OnUserMessageNotify)
	ON_NOTIFY_REFLECT(NM_CLICK, OnClick)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVpeListCtrl message handlers

void CVpeListCtrl::OnDestroy() 
{
	DeleteAllItems();	
	CListCtrl::OnDestroy();
	// TODO: Add your message handler code here
}



void CVpeListCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC*		pDC			= CDC::FromHandle(lpDrawItemStruct->hDC);
	CVpeLParam*	VpeLParam	= GetVpeLParam(lpDrawItemStruct->itemID);
	void*		VpeVoid		= NULL;
	CWnd*		pWnd		= NULL;
	CRect		rcItem;
	rcItem	= GetCellRect(lpDrawItemStruct->itemID, 0);
	rcItem.bottom+= 1;
	rcItem.left	+= 1;
	pDC->Rectangle(rcItem);
	rcItem.bottom -= 1;
	rcItem.left	+= 1;
	rcItem.top	+= 1;
	pDC->DrawText(CListCtrl::GetItemText(lpDrawItemStruct->itemID,0), rcItem, 
					DT_SINGLELINE | DT_LEFT | DT_VCENTER);
		
	rcItem	= GetCellRect(lpDrawItemStruct->itemID, 1);
	rcItem.bottom+= 1;
	pDC->Rectangle(rcItem);
	rcItem.bottom -= 1;
	rcItem.left		+= 2;
	rcItem.top		+= 1;
	rcItem.bottom	-= 1;
	if (NO_CONTROL	!= VpeLParam->GetControlType())
		rcItem.right -= rcItem.Height();
	if (VpeLParam->GetOPType() == FPSPROPERTYITEMTYPE_COLOR)
		pDC->FillSolidRect(rcItem, (COLORREF)VpeLParam->GetData());
	else
		pDC->DrawText(FindText(lpDrawItemStruct->itemID, VpeLParam), rcItem, 
						DT_SINGLELINE | DT_LEFT | DT_VCENTER);
	rcItem.left		= rcItem.right - 1;
	rcItem.top		-= 1;
	rcItem.right	+= rcItem.Height();
	switch (VpeLParam->GetControlType())
	{	//	Can not use Bitblt here because rcItem.Height() are different
		//	for different screen resolution and Font size, but Vpe bitmap
		//	are always the same size.
		case 	SPIN_CONTROL:
			pDC->StretchBlt(rcItem.left,rcItem.top,
							rcItem.Height(),rcItem.Height(),
							&m_Bitmap_DC,
							SPIN_BITMP*16,0,
							16,16,
							SRCCOPY);
		break;
		case 	BUTTON_CONTROL:
			pDC->StretchBlt(rcItem.left,rcItem.top,
							rcItem.Height(),rcItem.Height(),
							&m_Bitmap_DC,
							BUTTON_UP_BITMAP*16,0,
							16,16,
							SRCCOPY);
		break;
		case 	NO_CONTROL:
		default:
		break;
	}
}

void CVpeListCtrl::Initial(CString Title, int	TitleWidth,
						  CString Data,	 int	DataWidth)
{
	CListCtrl::InsertColumn( 0, Title,	LVCFMT_LEFT, TitleWidth);
	CListCtrl::InsertColumn( 1, Data,	LVCFMT_LEFT, DataWidth);
}

BOOL CVpeListCtrl::AddItem(CString			Information, 
						  CString			Data, 
						  OPERATION_TYPE	Operation_type,
						  void*				InputStringList,
  						  void*				param)
{
	if ((Information.IsEmpty())||
		(FPSPROPERTYITEMTYPE_UNKNOW==Operation_type))
		return FALSE;
	
	if (Operation_type == FPSPROPERTYITEMTYPE_DATE) { //das alte CDateTimeCtrl konnte nicht gelöscht werden
		if (m_VpeDateTimeCtrl) {
			delete m_VpeDateTimeCtrl;
			m_VpeDateTimeCtrl = NULL;
		}
	}
	LV_ITEM lv;
	memset(&lv, 0, sizeof(lv));
	lv.state		= 0;
    lv.iImage		= 0;
	
	lv.iItem		= CListCtrl::GetItemCount();
	lv.iSubItem		= 0;
	lv.mask			= LVIF_TEXT|LVIF_PARAM;
	lv.lParam		= (DWORD) SetRelatedInfo(Operation_type, InputStringList, Data,param);
	lv.pszText		= (LPTSTR)(LPCTSTR)Information;
	lv.cchTextMax	= Information.GetLength();
	int	index		= CListCtrl::InsertItem(&lv);

	lv.iItem		= index;
	lv.iSubItem		= 1;
	lv.mask			= LVIF_TEXT;
	lv.lParam		= NULL;
	lv.pszText		= (LPTSTR)(LPCTSTR)Data;
	lv.cchTextMax	= Data.GetLength();
	CListCtrl::SetItem(&lv);
	return TRUE;
}

BOOL CVpeListCtrl::AddItem(CString			Information, 
						  int				Data, 
						  OPERATION_TYPE	Operation_type,
						  void*				InputStringList,
						  void*				param)
{
	CString temp = "";
	temp.Format("%d", Data);
	return AddItem (Information, temp,
					Operation_type,InputStringList);
}

BOOL CVpeListCtrl::AddItem(CString			Information, 
						  long				Data, 
						  OPERATION_TYPE	Operation_type,
						  void*				InputStringList,
						  void*				param)
{
	CString temp = "";
	temp.Format("%ld", Data);
	return AddItem (Information, temp,
					Operation_type,InputStringList);
}

CRect CVpeListCtrl::GetCellRect(int nItem, int nColumn)
{
	static CRect rectItem;
	static int nWidth = 0;
	static int cx = 0;

	// Get the rectangle to output the string
	if (0 == nColumn)
	{
		CListCtrl::GetItemRect(nItem, rectItem, LVIR_LABEL);
		rectItem.left	-= 2;
		nWidth = rectItem.Width();
		cx = 0;
	}
	else
	{
		LV_COLUMN column;
		column.mask = LVCF_WIDTH;        // Set the mask to only return the width

		CListCtrl::GetColumn(nColumn - 1, &column); // Get column width information.
		cx += column.cx;                 // Increment for multiple column widths.

		CListCtrl::GetColumn(nColumn, &column);
		nWidth = column.cx;
	}

	CRect rectCell = rectItem;
	rectCell.left = rectItem.left + cx;
	rectCell.right = rectCell.left + nWidth;
	return rectCell;
}

CString CVpeListCtrl::FindText(int Index, CVpeLParam*	VpeLParam)
{
	CString		DataString;
	switch (VpeLParam->GetOPType())
	{
		case FPSPROPERTYITEMTYPE_FONT:
			DataString	= ((LOGFONT*)VpeLParam->GetData())->lfFaceName;
		break;
		case FPSPROPERTYITEMTYPE_BOOL:
			if (VpeLParam->GetData())
				DataString	= "TRUE";
			else
				DataString	= "FALSE";
		break;
		default:
			DataString = CListCtrl::GetItemText(Index,1);
		break;
	}
	return DataString;
}

void CVpeListCtrl::VpeOutText(CString	VpeString, CDC* pDC, CRect* rect)
{
	CRect	VpeRect	= rect;
	pDC->Rectangle(VpeRect);
	VpeRect.left	+= 2;
	VpeRect.top	+= 1;
	pDC->DrawText(VpeString, VpeRect, 
				DT_SINGLELINE | DT_LEFT | DT_VCENTER);
}

void* CVpeListCtrl::SetRelatedInfo(OPERATION_TYPE Operation_type, 
								  void*			InputStringList,
								  CString		Data,
								  void*			param)
{
	CVpeLParam*	VpeLParam	= new CVpeLParam;
	CStringList*			VpeStringList;
	void*		pReturnVoid	= NULL;
	LOGFONT*	VpeFont;
	CRect		rect(0,0,0,0);
	VpeLParam->SetParam(param);
	
	switch (Operation_type)
	{
		case FPSPROPERTYITEMTYPE_INTEGER:			// CVpeEditBox
		case FPSPROPERTYITEMTYPE_LONG:				// CVpeEditBox
			VpeLParam->SetInfo(Operation_type, SPIN_CONTROL);
		break;
		case FPSPROPERTYITEMTYPE_FONT:				// Button
			VpeFont	= new LOGFONT;
			FontPassing((LOGFONT*)InputStringList, VpeFont);
			VpeLParam->SetInfo(Operation_type, BUTTON_CONTROL, VpeFont);
		break;
		case FPSPROPERTYITEMTYPE_FILE_IMG:					// Button
		case FPSPROPERTYITEMTYPE_FILE_HTML:				// Button
		case FPSPROPERTYITEMTYPE_FILE_MEDIA:				// Button
			VpeLParam->SetInfo(Operation_type, BUTTON_CONTROL);
		break;
		case FPSPROPERTYITEMTYPE_COLOR:				// Button
			VpeLParam->SetInfo(Operation_type, BUTTON_CONTROL, InputStringList);
		break;
		case FPSPROPERTYITEMTYPE_COMBOBOX:			// CComboBox
			VpeStringList	= new CStringList;
			DataPassing((CStringList*)InputStringList, VpeStringList);
			VpeLParam->SetInfo(Operation_type, NO_CONTROL, (void*)VpeStringList);
		break;
		case FPSPROPERTYITEMTYPE_TEXT:				// CVpeEditBox
		case FPSPROPERTYITEMTYPE_TEXTLONG:
		case FPSPROPERTYITEMTYPE_UNKNOW:				// ERROR
			VpeLParam->SetInfo(Operation_type, NO_CONTROL);
		break;
		case FPSPROPERTYITEMTYPE_BOOL:				// DoubleClick
			VpeLParam->SetInfo(Operation_type, NO_CONTROL, InputStringList);
		break;
		case FPSPROPERTYITEMTYPE_DATE:				// CDate
			VpeLParam->SetInfo(Operation_type, NO_CONTROL);
		break;
		default:
		break;
	}
	return (void*) VpeLParam;
}

void CVpeListCtrl::DataPassing(CStringList*	InputStringList, 
							  CStringList*	VpeStringList)
{
	if (InputStringList)
	{
		POSITION	pos	= InputStringList->GetHeadPosition();
		while (pos)
			VpeStringList->AddTail(InputStringList->GetNext(pos));
	}
}

void CVpeListCtrl::FontPassing(LOGFONT*	InputStringList, 
							  LOGFONT*	VpeFont)
{
	VpeFont->lfHeight		= InputStringList->lfHeight;   
	VpeFont->lfWidth			= InputStringList->lfWidth;   
	VpeFont->lfEscapement	= InputStringList->lfEscapement;   
	VpeFont->lfOrientation	= InputStringList->lfOrientation;
	VpeFont->lfWeight		= InputStringList->lfWeight;   
	VpeFont->lfItalic		= InputStringList->lfItalic;   
	VpeFont->lfUnderline		= InputStringList->lfUnderline;   
	VpeFont->lfStrikeOut		= InputStringList->lfStrikeOut;
	VpeFont->lfCharSet		= InputStringList->lfCharSet;   
	VpeFont->lfOutPrecision	= InputStringList->lfOutPrecision;   
	VpeFont->lfClipPrecision	= InputStringList->lfClipPrecision;
	VpeFont->lfQuality		= InputStringList->lfQuality;   
	VpeFont->lfPitchAndFamily= InputStringList->lfPitchAndFamily;   
	lstrcpy(VpeFont->lfFaceName, (const char*) InputStringList->lfFaceName);
}

BOOL CVpeListCtrl::DeleteAllItems()
{
	while (CListCtrl::GetItemCount())
		DeleteItem(0);
	return TRUE;
}

BOOL CVpeListCtrl::DeleteItem( int nItem )
{
	CVpeLParam*	VpeLParam	= GetVpeLParam(nItem);
	void*		VpeVoid		= VpeLParam->GetData();
	LOGFONT*	VpeFont;
	if (NULL	!= VpeVoid)
	{
		CStringList*		VpeStringList		= NULL;
		switch (VpeLParam->GetOPType())
		{
			case FPSPROPERTYITEMTYPE_FONT:				// Button
				VpeFont		=	(LOGFONT*)VpeLParam->GetData();
				delete VpeFont;
			break;
			case FPSPROPERTYITEMTYPE_COMBOBOX:			// CComboBox
				VpeStringList =	(CStringList*)VpeVoid;
				delete VpeStringList;
			break;
			case FPSPROPERTYITEMTYPE_COLOR:				// Button
			case FPSPROPERTYITEMTYPE_FILE_IMG:			// Button
			case FPSPROPERTYITEMTYPE_FILE_HTML:			// Button
			case FPSPROPERTYITEMTYPE_FILE_MEDIA:		// Button
			case FPSPROPERTYITEMTYPE_DATE:				// CVpeDateTime
			case FPSPROPERTYITEMTYPE_INTEGER:			// CVpeEditBox
			case FPSPROPERTYITEMTYPE_LONG:				// CVpeEditBox
			case FPSPROPERTYITEMTYPE_TEXT:				// CVpeEditBox
			case FPSPROPERTYITEMTYPE_TEXTLONG:				// CVpeEditBox
			case FPSPROPERTYITEMTYPE_UNKNOW:			// ERROR
			case FPSPROPERTYITEMTYPE_BOOL:				// DoubleClick
			break;
			default:
			break;
		}
	}
	delete	VpeLParam;	
	CListCtrl::DeleteItem(nItem);
	return TRUE;
}

CVpeLParam*	CVpeListCtrl::GetVpeLParam(int Index)
{
	LVITEM	Item;
	Item.mask		= LVIF_PARAM;
	Item.iItem		= Index;
	Item.iSubItem	= 0;
	if (!CListCtrl::GetItem(&Item)) return NULL;
	else return (CVpeLParam*)Item.lParam;
}

BOOL	CVpeListCtrl::GetData(int				Index,
							 OPERATION_TYPE&	Op_type,
							 CString&			Title,
							 CString&			Data,
							 void*&				DataPointer,
							 void*&             param)
{
	if (Index>=CListCtrl::GetItemCount())
		return FALSE;
	CVpeLParam*	VpeLParam	= GetVpeLParam(Index);
	Op_type	= VpeLParam->GetOPType();
	param = VpeLParam->GetParam();

	Title	= CListCtrl::GetItemText(Index,0);
	switch (Op_type)
	{
		case FPSPROPERTYITEMTYPE_INTEGER:			// CVpeEditBox
		case FPSPROPERTYITEMTYPE_LONG:				// CVpeEditBox
		case FPSPROPERTYITEMTYPE_TEXT:				// CVpeEditBox
		case FPSPROPERTYITEMTYPE_TEXTLONG:			// CVpeEditBox
		case FPSPROPERTYITEMTYPE_FILE_HTML:				// Button
		case FPSPROPERTYITEMTYPE_FILE_MEDIA:			// Button
		case FPSPROPERTYITEMTYPE_FILE_IMG:				// Button
		case FPSPROPERTYITEMTYPE_DATE:				// CDateTimeCtrl
		case FPSPROPERTYITEMTYPE_COMBOBOX:			// CComboBox
			Data		= CListCtrl::GetItemText(Index,1);
			DataPointer	= NULL;
		break;
		case FPSPROPERTYITEMTYPE_BOOL:				// DoubleClick
			Data		= CListCtrl::GetItemText(Index,1);
			DataPointer	= VpeLParam->GetData();
		break;
		case FPSPROPERTYITEMTYPE_FONT:				// Button
		case FPSPROPERTYITEMTYPE_COLOR:				// Button
			DataPointer	= VpeLParam->GetData();
		break;
		case FPSPROPERTYITEMTYPE_UNKNOW:			// ERROR
			return FALSE;
		default:
		break;
	}
	return TRUE;
}

BOOL	CVpeListCtrl::FindData(CString			Title,
							  int&				Index,
							  OPERATION_TYPE&	Op_type,
							  CString&			Data,
							  void*&			DataPointer,
							  void*&			param)
{
	if (this->m_hWnd == NULL) return -1;
	Index	= 0;
	BOOL	FindIt	= FALSE;
	while ((!FindIt)&&
			CListCtrl::GetItemCount()>Index)
	{
		if (CListCtrl::GetItemText(Index, 0) == Title)
			FindIt = TRUE;
		else
			Index++;
	}
	if (!FindIt)
		return FALSE;
	return GetData(Index,Op_type,Title,Data,DataPointer,param);
}

BOOL CVpeListCtrl::GetTitle(int	Index, CString& Title)
{
	if (Index>CListCtrl::GetItemCount())
		return FALSE;
	Title = CListCtrl::GetItemText(Index, 0);
	return TRUE;
}

void CVpeListCtrl::operateItemAtPoint(CPoint point) {
	int		Index	= CListCtrl::HitTest(point);
	if (LB_ERR	== Index)
		return;
	CRect	rcItem	= GetCellRect(Index, 0);
	rcItem	= GetCellRect(Index, 1);
	
	if (!rcItem.PtInRect(point))
		return;
	CVpeLParam*	VpeLParam	= GetVpeLParam(Index);
	CString	Data;

	if (m_VpeDateTimeCtrl) { 
		delete m_VpeDateTimeCtrl;
		m_VpeDateTimeCtrl	= NULL;
	}	
	switch (VpeLParam->GetOPType())
	{
		case FPSPROPERTYITEMTYPE_INTEGER:			// CVpeEditBox
			rcItem.right -= rcItem.Height();
			if (!rcItem.PtInRect(point))
				OperateSpinInt( Index, 
								point.y > (rcItem.top + rcItem.Height() / 2));
			else
				OperateEditBox(Index, rcItem, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_LONG:				// CVpeEditBox
			rcItem.right -= rcItem.Height();
			if (!rcItem.PtInRect(point))
				OperateSpinLong(Index, 
								point.y > (rcItem.top + rcItem.Height() / 2));
			else
				OperateEditBox(Index, rcItem, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_TEXT:				// CVpeEditBox
			OperateEditBox(Index, rcItem, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_TEXTLONG:				// CVpeEditBox
			OperateLongEditCtrl(Index, rcItem);
		break;
		case FPSPROPERTYITEMTYPE_FILE_HTML:				// Button
			rcItem.right -= rcItem.Height();
			if (!rcItem.PtInRect(point))
				OperateFile_Html(Index, rcItem);
			else
				OperateEditBox(Index, rcItem, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_FILE_IMG:				// Button
			rcItem.right -= rcItem.Height();
			if (!rcItem.PtInRect(point))
				OperateFile_Img(Index, rcItem);
			else
				OperateEditBox(Index, rcItem, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_FILE_MEDIA:				// Button
			rcItem.right -= rcItem.Height();
			if (!rcItem.PtInRect(point))
				OperateFile_Media(Index, rcItem);
			else
				OperateEditBox(Index, rcItem, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_DATE:			  // CDateTimeCtrl
			OperateDateTimeCtrl(Index, rcItem);
		break;
		case FPSPROPERTYITEMTYPE_COMBOBOX:			// CComboBox
			OperateComboBox(Index, rcItem, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_BOOL:				// DoubleClick
			OperateBOOL(Index, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_FONT:				// Button
			rcItem.right -= rcItem.Height();
			if (!rcItem.PtInRect(point))
				OperateFont(Index, rcItem, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_COLOR:				// Button
			rcItem.right -= rcItem.Height();
			if (!rcItem.PtInRect(point))
				OperateColor(Index, rcItem, VpeLParam);
		break;
		case FPSPROPERTYITEMTYPE_UNKNOW:			// ERROR
		default:
		break;
	}
}

void CVpeListCtrl::OnClick(NMHDR* pNMHDR, LRESULT* pResult) 
{
	DWORD	dwPos	= ::GetMessagePos();
	CPoint	point((int) LOWORD (dwPos), (int)HIWORD(dwPos));
	ScreenToClient(&point);
	
	operateItemAtPoint(point);

	*pResult = 1;
}

void CVpeListCtrl::OperateBOOL(int Index, CVpeLParam*&	VpeLParam)
{
	if (VpeLParam->GetData())
	{
		VpeLParam->SetData((void*)0);
		CListCtrl::SetItemText(Index,1,"FALSE");
	}
	else
	{
		VpeLParam->SetData((void*)1);
		CListCtrl::SetItemText(Index,1,"TRUE");
	}
}

void CVpeListCtrl::OperateFont(int	Index, CRect rcItem, CVpeLParam*&	VpeLParam)
{
	DrawDownButton(rcItem);
	LOGFONT*	VpeFont	= (LOGFONT*)VpeLParam->GetData();
	CFontDialog dlg (VpeFont);
	if (dlg.DoModal() == IDOK)
	{
		if (!VpeFont)
			VpeFont = new LOGFONT;
		dlg.GetCurrentFont(VpeFont);
		VpeLParam->SetData((void*) VpeFont);
		CListCtrl::SetItemText(Index,1,VpeFont->lfFaceName);
	}
}

void CVpeListCtrl::OperateColor(int	Index, CRect rcItem, CVpeLParam*&	VpeLParam)
{
	DrawDownButton(rcItem);
	CColorDialog	dlg((COLORREF)VpeLParam->GetData());
	if (dlg.DoModal() == IDOK)
	{
		VpeLParam->SetData((void*) dlg.GetColor());
		RedrawWindow();
	}
}

void CVpeListCtrl::OperateSpinInt(int	Index, BOOL	Incerasing)
{
	CString Data	= CListCtrl::GetItemText(Index, 1);
	int		DataInt	= atoi(Data);
	if (Incerasing)
	{
		if (32767>DataInt)
			DataInt++;
	}
	else
	{
		if (-32768 <DataInt)
			DataInt--;
	}
	CString temp = "";
	temp.Format("%d", DataInt);
	CListCtrl::SetItemText(Index,1,temp);
}

void CVpeListCtrl::OperateSpinLong(int	Index, BOOL	Incerasing)
{
	CString Data	= CListCtrl::GetItemText(Index, 1);
	long	DataInt	= atol(Data);
	if (Incerasing)
	{
		if (2147483647	> DataInt)
			DataInt++;
	}
	else
	{
			if (-2147483647	< DataInt)
				DataInt--;
	}
	CString temp = "";
	temp.Format("%ld", DataInt);
	CListCtrl::SetItemText(Index,1,temp);
}

void CVpeListCtrl::OperateFile_Html(int	Index, CRect rcItem)
{
	DrawDownButton(rcItem);

	CString templ = CListCtrl::GetItemText(Index, 1);
	CString templ_org = templ;
	CFileDialogs fd;

	fd.DoDlgHTML(m_VorlagenVerz,&templ);
	if (templ != templ_org) CListCtrl::SetItemText(Index,1,templ);

	UpdateData(FALSE);
}

void CVpeListCtrl::OperateFile_Img(int	Index, CRect rcItem)
{
	DrawDownButton(rcItem);

	CString templ = CListCtrl::GetItemText(Index, 1);
	CString templ_org = templ;
	CFileDialogs fd;

	fd.DoDlgImg(m_VorlagenVerz,&templ);
	if (templ != templ_org) CListCtrl::SetItemText(Index,1,templ);

	UpdateData(FALSE);
}


void CVpeListCtrl::OperateFile_Media(int	Index, CRect rcItem)
{
	DrawDownButton(rcItem);

	CString templ = CListCtrl::GetItemText(Index, 1);
	CString templ_org = templ;
	CFileDialogs fd;

	fd.DoDlgMedia(m_VorlagenVerz,&templ);
	if (templ != templ_org) CListCtrl::SetItemText(Index,1,templ);

	UpdateData(FALSE);
}


void CVpeListCtrl::OperateEditBox (int			Index,
								  CRect			rcItem,
								  CVpeLParam*	VpeLParam)
{
	if (m_VpeEdit)
		delete m_VpeEdit;
	m_VpeEdit = new CVpeEdit;
	m_VpeEdit->Create(this, rcItem, Index);
	m_VpeEdit->SetWindowText(CListCtrl::GetItemText(Index,1));
}

void CVpeListCtrl::OperateComboBox(int			Index,  
								  CRect			rcItem,
								  CVpeLParam*	VpeLParam)
{
	CStringList*	VpeStringList	= (CStringList*) VpeLParam->GetData();
	
	if (m_VpeComBoBox)
		delete m_VpeComBoBox;
	m_VpeComBoBox = new CVpeComboBox;
	rcItem.bottom += 100;
	m_VpeComBoBox->Create(this, rcItem, Index);
	
		POSITION pos = VpeStringList->GetHeadPosition();
		while (pos)
			m_VpeComBoBox->AddString(VpeStringList->GetNext(pos));
		Index	= m_VpeComBoBox->FindStringExact(-1,CListCtrl::GetItemText(Index,1));
		if (LB_ERR != Index)
			m_VpeComBoBox->SetCurSel(Index);
	
}





void CVpeListCtrl::OperateDateTimeCtrl(int			Index,  
									   CRect		rcItem)
{
	if (m_VpeDateTimeCtrl)
		delete m_VpeDateTimeCtrl;
	m_VpeDateTimeCtrl = new CVpeDateTimeCtrl();
	rcItem.bottom += 4;
	if (m_VpeDateTimeCtrl->Create(this, rcItem, Index))
	{
		CString x = CListCtrl::GetItemText(Index,1);
		COleDateTime oleDateTime;
		if (x.IsEmpty()) { // Feld noch leer
			oleDateTime=COleDateTime::GetCurrentTime();
		} else {
			int iPos = 0;
			CString strDay = x.Tokenize(".", iPos);
			CString strMonth = x.Tokenize(".", iPos);
			CString strYear = x.Tokenize(".", iPos);
			oleDateTime.SetDateTime(atoi(strYear), atoi(strMonth), atoi(strDay),0,0,0);
		}
		m_VpeDateTimeCtrl->SetTime(oleDateTime);
	}
	else
	{
		delete m_VpeDateTimeCtrl;
		m_VpeDateTimeCtrl	= NULL;
	}
}



void CVpeListCtrl::OperateLongEditCtrl(int			Index,  
									   CRect		rcItem)
{
	if (m_VpeLongEditCtrl)
		delete m_VpeLongEditCtrl;
	m_VpeLongEditCtrl = new CVpeLongEditCtrl();
	rcItem.bottom += 4;
	m_VpeLongEditCtrl->Create(this, rcItem, Index);
	m_VpeLongEditCtrl->SetWindowText(CListCtrl::GetItemText(Index,1));
}



/*afx_msg LONG CVpeListCtrl::OnUserMessageNotify(LONG nID, LONG Index)
{
	if (Index < 0) return 0;

	if (m_pModifiedFlag) *m_pModifiedFlag = TRUE;

	switch (nID)
	{
		case Vpe_EDIT_UNIT:
			UpdateEditBox((int)Index);
		break;
		case Vpe_EDIT_LONG:
			UpdateLongEdit((int)Index);
		break;
		case Vpe_COMBOBOX_UINT:
			UpdateComboBox((int)Index);
		break;
		case Vpe_DATETIME_UINT:
			UpdateDateTimeCtrl((int)Index);
		break;
		default:
		break;
	}
	return 0;
}
*/
afx_msg LRESULT CVpeListCtrl::OnUserMessageNotify(WPARAM nID, LPARAM Index)
{
	if (Index < 0) return 0;

	if (m_pModifiedFlag) *m_pModifiedFlag = TRUE;

	switch (nID)
	{
		case Vpe_EDIT_UNIT:
			UpdateEditBox((int)Index);
		break;
		case Vpe_EDIT_LONG:
			UpdateLongEdit((int)Index);
		break;
		case Vpe_COMBOBOX_UINT:
			UpdateComboBox((int)Index);
		break;
		case Vpe_DATETIME_UINT:
			UpdateDateTimeCtrl((int)Index);
		break;
		default:
		break;
	}
	return 0;
}


void CVpeListCtrl::UpdateLongEdit(int	Index)
{
	if (m_VpeLongEditCtrl)
	{
		if (!m_VpeLongEditCtrl->m_bESC)
		{
			CString	Data;
			m_VpeLongEditCtrl->GetWindowText(Data);
			CListCtrl::SetItemText(Index,1,Data);
		}
		//delete	m_VpeLongEditCtrl;
		//m_VpeLongEditCtrl	= NULL;
		SetFocus();
	}
}




void CVpeListCtrl::UpdateEditBox(int	Index)
{
	if (m_VpeEdit)
	{
		if (!m_VpeEdit->m_bESC)
		{
			CVpeLParam*	VpeLParam	= GetVpeLParam(Index);
			if (VpeLParam) {
				CString	Data;
				m_VpeEdit->GetWindowText(Data);
				switch (VpeLParam->GetOPType())
				{
					case FPSPROPERTYITEMTYPE_INTEGER:			// CVpeEditBox
						Data.Format("%d", atoi(Data));
					break;
					case FPSPROPERTYITEMTYPE_LONG:				// CVpeEditBox
						Data.Format("%ld", atol(Data));
					break;
					default:
					break;
				}
				CListCtrl::SetItemText(Index,1,Data);
			}
		}
		//delete	m_VpeEdit;
		//m_VpeEdit	= NULL;
		//SetFocus();
	}
}







void CVpeListCtrl::UpdateComboBox(int	Index)
{
	if (m_VpeComBoBox)
	{
		if (!m_VpeComBoBox->m_bESC)
		{
			CString	Data;
			m_VpeComBoBox->GetWindowText(Data);
			CListCtrl::SetItemText(Index,1,Data);
		}
		//delete m_VpeComBoBox;
		//m_VpeComBoBox	= NULL;
	}
}

void CVpeListCtrl::UpdateDateTimeCtrl(int	Index)
{
	if (m_VpeDateTimeCtrl)
	{
		if (!m_VpeDateTimeCtrl->m_bESC)
		{
			CString	Data;
			m_VpeDateTimeCtrl->GetWindowText(Data);
			CListCtrl::SetItemText(Index,1,Data);
		}
		if (m_VpeDateTimeCtrl->m_bCLEAR) {
			CListCtrl::SetItemText(Index,1,"");
		}
	}
}

void CVpeListCtrl::DrawDownButton(CRect&	rcItem)
{
	CDC*	pDC	= GetDC();
	rcItem.left= rcItem.right;
	rcItem.right += rcItem.Height();
	pDC->StretchBlt(rcItem.left,rcItem.top,
					rcItem.Height(),rcItem.Height(),
					&m_Bitmap_DC,
					BUTTON_DOWN_BITMAP*16,0,
					16,16,
					SRCCOPY);
}

/////////////////////////////////////////////////////////////////////////////
// CVpeEdit

CVpeEdit::CVpeEdit()
{
	m_bESC	= FALSE;
}

CVpeEdit::~CVpeEdit()
{
}


BEGIN_MESSAGE_MAP(CVpeEdit, CEdit)
	//{{AFX_MSG_MAP(CVpeEdit)
	ON_WM_KILLFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVpeEdit message handlers
BOOL CVpeEdit::Create(CWnd* pParentWnd,
					 CRect rect, 
					 int Index)
{
	m_Index	= Index;
	if (!pParentWnd)
		return FALSE;
	BOOL	returnValue	= CEdit::Create(ES_LEFT|WS_BORDER|WS_CHILD|
										WS_VISIBLE|ES_AUTOHSCROLL, 
										rect, 
										pParentWnd, 
										Vpe_EDIT_UNIT);
	SetFocus();
	return returnValue;
}

void CVpeEdit::OnKillFocus(CWnd* pNewWnd) 
{
	if (pNewWnd) {
		// Wenn wiederholt in Edit-Feld geklickt -> Behalte Focus!!!
		DWORD	dwPos	= ::GetMessagePos();
		CPoint	point((int) LOWORD (dwPos), (int)HIWORD(dwPos));
		CRect rect;
		GetWindowRect(rect);
		if (rect.PtInRect(point)) return;
	}
	pNewWnd = GetParent();
	CEdit::OnKillFocus(pNewWnd);
	GetParent()->SendMessage(WM_USER_MESSAGE_NOTIFY, 
							 (WPARAM) Vpe_EDIT_UNIT, 
	     					 (LPARAM) m_Index);
	this->ShowWindow(SW_HIDE);
}

BOOL CVpeEdit::PreTranslateMessage(MSG* pMsg) 
{
	if( pMsg->message == WM_KEYDOWN )
	{
		switch (pMsg->wParam)
		{
			case VK_ESCAPE:
				m_bESC = TRUE;
			case VK_RETURN:
				OnKillFocus(NULL);
				return 1;
			break;
			default:
			break;
		}
	}
	return CEdit::PreTranslateMessage(pMsg);
}


/////////////////////////////////////////////////////////////////////////////
// CVpeComboBox

CVpeComboBox::CVpeComboBox()
{
	m_bESC	= FALSE;
}

CVpeComboBox::~CVpeComboBox()
{
}


BEGIN_MESSAGE_MAP(CVpeComboBox, CComboBox)
	//{{AFX_MSG_MAP(CVpeComboBox)
	ON_WM_KILLFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CVpeComboBox message handlers

BOOL CVpeComboBox::Create(CWnd* pParentWnd, CRect rect, int Index)
{
	m_Index			= Index;
	if (!pParentWnd)
		return FALSE;
	
	BOOL	returnValue	= CComboBox::Create(WS_VISIBLE|WS_CHILD|
											WS_VSCROLL|WS_GROUP|WS_TABSTOP|
											CBS_SORT|CBS_DROPDOWNLIST, 
											rect, 
											pParentWnd, 
											Vpe_COMBOBOX_UINT);
	SetFocus();
	return returnValue;
}

void CVpeComboBox::OnKillFocus(CWnd* pNewWnd) 
{
	// Wenn wiederholt in Edit-Feld geklickt -> Behalte Focus!!!
	DWORD	dwPos	= ::GetMessagePos();
	CPoint	point((int) LOWORD (dwPos), (int)HIWORD(dwPos));
	CRect rect;
	GetWindowRect(rect);
	if (rect.PtInRect(point)) return;

	CComboBox::OnKillFocus(pNewWnd);
	// TODO: Add your message handler code here
	GetParent()->SendMessage(WM_USER_MESSAGE_NOTIFY, 
							 (WPARAM) Vpe_COMBOBOX_UINT, 
	     					 (LPARAM) m_Index);

	this->ShowWindow(SW_HIDE);
}

BOOL CVpeComboBox::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if( pMsg->message == WM_KEYDOWN )
	{
		switch (pMsg->wParam)
		{
			case VK_ESCAPE:
				m_bESC = TRUE;
			case VK_RETURN:
				GetParent()->SetFocus();
				return 1;
			break;
			default:
			break;
		}
	}
	return CComboBox::PreTranslateMessage(pMsg);
}



/////////////////////////////////////////////////////////////////////////////
// CVpeDateTime

CVpeDateTimeCtrl::CVpeDateTimeCtrl()
{
	m_bESC	 = FALSE;
	m_bCLEAR = FALSE;
}

CVpeDateTimeCtrl::~CVpeDateTimeCtrl()
{
}


BEGIN_MESSAGE_MAP(CVpeDateTimeCtrl, CDateTimeCtrl)
	//{{AFX_MSG_MAP(CVpeDateTimeCtrl)
	ON_WM_KILLFOCUS()
	//}}AFX_MSG_MAP
	ON_WM_SETFOCUS()
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CVpeDateTimeCtrl message handlers

BOOL CVpeDateTimeCtrl::Create(CWnd* pParentWnd, CRect rect, int Index)
{
	m_Index			= Index;
	if (!pParentWnd)
		return FALSE;
	
	BOOL	returnValue	= CDateTimeCtrl::Create(WS_VISIBLE|WS_CHILD|
											WS_GROUP|WS_TABSTOP & ~DTS_UPDOWN & ~WS_BORDER,   
											rect, 
											pParentWnd, 
											Vpe_DATETIME_UINT);
	SetFocus();
	return returnValue;
}

void CVpeDateTimeCtrl::OnKillFocus(CWnd* pNewWnd) 
{
	if (pNewWnd) {
		// Wenn wiederholt in Edit-Feld geklickt -> Behalte Focus!!!
		DWORD	dwPos	= ::GetMessagePos();
		CPoint	point((int) LOWORD (dwPos), (int)HIWORD(dwPos));
		CRect rect;
		GetWindowRect(rect);
		if (rect.PtInRect(point)) return;
	}

	if (pNewWnd == NULL) pNewWnd = GetParent();
	
	GetParent()->SendMessage(WM_USER_MESSAGE_NOTIFY, 
								 (WPARAM) Vpe_DATETIME_UINT, 
	     						 (LPARAM) m_Index);
	/*ShowWindow(SW_HIDE);*/

	CDateTimeCtrl::OnKillFocus(pNewWnd);
}

BOOL CVpeDateTimeCtrl::PreTranslateMessage(MSG* pMsg) 
{
	if( pMsg->message == WM_KEYDOWN )
	{
		switch (pMsg->wParam)
		{

			case VK_DELETE:
				m_bCLEAR = TRUE;
				OnKillFocus(NULL);
				return 1;
			case VK_ESCAPE:
				m_bESC = TRUE;
				OnKillFocus(NULL);
				return 1;
			case VK_RETURN:
				OnKillFocus(NULL);
				//GetParent()->SetFocus();
				return 1;
			break;
			default:
			break;
		}
	}
	return CDateTimeCtrl::PreTranslateMessage(pMsg);
}





/////////////////////////////////////////////////////////////////////////////
// CVpeLongEdit

CVpeLongEditCtrl::CVpeLongEditCtrl()
{
	m_bESC	 = FALSE;
	m_bCLEAR = FALSE;
}

CVpeLongEditCtrl::~CVpeLongEditCtrl()
{
}


BEGIN_MESSAGE_MAP(CVpeLongEditCtrl, CEdit)
	//{{AFX_MSG_MAP(CVpeLongEditCtrl)
	ON_WM_KILLFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CVpeLongEditCtrl message handlers

BOOL CVpeLongEditCtrl::Create(CWnd* pParentWnd, CRect rect, int Index)
{
	m_Index			= Index;
	if (!pParentWnd)
		return FALSE;
	
	rect.bottom += 100 ;
	BOOL	returnValue	= CEdit::Create(ES_LEFT|WS_BORDER|WS_CHILD|
										WS_VISIBLE|ES_MULTILINE|ES_AUTOVSCROLL,    
											rect, 
											pParentWnd, 
											Vpe_EDIT_LONG);
	SetFocus();
	return returnValue;
}

void CVpeLongEditCtrl::OnKillFocus(CWnd* pNewWnd) 
{
	if (pNewWnd) {
		// Wenn wiederholt in Edit-Feld geklickt -> Behalte Focus!!!
		DWORD	dwPos	= ::GetMessagePos();
		CPoint	point((int) LOWORD (dwPos), (int)HIWORD(dwPos));
		CRect rect;
		GetWindowRect(rect);
		if (rect.PtInRect(point)) return;
	}

	pNewWnd = GetParent();
	CEdit::OnKillFocus(pNewWnd);
	// TODO: Add your message handler code here
	GetParent()->SendMessage(WM_USER_MESSAGE_NOTIFY, 
							 (WPARAM) Vpe_EDIT_LONG, 
	     					 (LPARAM) m_Index);

	this->ShowWindow(SW_HIDE);
}

BOOL CVpeLongEditCtrl::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if( pMsg->message == WM_KEYDOWN )
	{
		switch (pMsg->wParam)
		{

			/*case VK_DELETE:
				m_bCLEAR = TRUE;
				GetParent()->SetFocus();
				return 1;*/
			case VK_ESCAPE:
				m_bESC = TRUE;
				GetParent()->SetFocus();
				return 1;
			case VK_RETURN:
				//CEdit::OnKillFocus(GetParent());
				//GetParent()->SendMessage(WM_USER_MESSAGE_NOTIFY, 
				//			 (WPARAM) Vpe_EDIT_LONG, 
	     		//			 (LPARAM) m_Index);
				//DestroyWindow();
				//this->ShowWindow(SW_HIDE);
				OnKillFocus(NULL);
				return 1;
			break;
			default:
			break;
		}
	}
	return CEdit::PreTranslateMessage(pMsg);
}


void CVpeListCtrl::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CListCtrl::OnShowWindow(bShow, nStatus);
	
	m_VpeEdit		 = new CVpeEdit;
	m_VpeEdit->Create(this, CRect(0,0,0,0), -1);
	m_VpeLongEditCtrl= new CVpeLongEditCtrl;
	m_VpeLongEditCtrl->Create(this, CRect(0,0,0,0), -1);

	
}

BOOL CVpeListCtrl::PreTranslateMessage(MSG* pMsg)
{
	if( pMsg->message == WM_KEYDOWN )
	{
		CString test = "";
		CWnd* pWnd = CWnd::FromHandle(pMsg->hwnd);
		
		switch (pMsg->wParam)
		{
		case VK_TAB: 
			{
				// Aktuelles Item feststellen
				CRect rect;
				pWnd->GetWindowRect(&rect);
				CPoint	point(rect.left+1, rect.top+1);
				ScreenToClient(&point);
				int		Index	= CListCtrl::HitTest(point);

				// Quasi UpdateData(1);
				WPARAM param = Vpe_EDIT_UNIT;
				CVpeLParam*	VpeLParam	= GetVpeLParam(Index);
				OPERATION_TYPE type = VpeLParam->GetOPType();
				if (type == FPSPROPERTYITEMTYPE_TEXTLONG) { param = Vpe_EDIT_LONG; }
				else if (type == FPSPROPERTYITEMTYPE_DATE) { param = Vpe_DATETIME_UINT; }
				else if (type == FPSPROPERTYITEMTYPE_COMBOBOX) { param = Vpe_COMBOBOX_UINT; }
				this->SendMessage(WM_USER_MESSAGE_NOTIFY, 
					 (WPARAM) param, 
	     			 (LPARAM) Index);

				// Letztes Item?
				if (Index == GetItemCount()-1) Index = -1;

				// Nächstes Item auswählen
				CRect	rcItem	= GetCellRect(Index+1, 0);
				rcItem	= GetCellRect(Index+1, 1);
				operateItemAtPoint(CPoint(rcItem.left+1, rcItem.top+1));
			}
			return TRUE;
		default: 
			break;
		}
	}
	
	return CListCtrl::PreTranslateMessage(pMsg);
}


BOOL CVpeDateTimeCtrl::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	CMonthCalCtrl* pCtrl = this->GetMonthCalCtrl();
	BOOL bHide = TRUE;
	if (pCtrl) {
		OnKillFocus(GetParent());
	}

	return CDateTimeCtrl::OnNotify(wParam, lParam, pResult);
}
