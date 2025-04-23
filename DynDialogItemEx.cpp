// DynDialogItemEx.cpp: implementation of the CDynDialogItemEx class.
//
// Written by Marcel Scherpenisse 
//        mailto:Marcel_Scherpenisse@insad.nl
//
// This code may be used in compiled form in any way you desire. This
// file may be redistributed unmodified by any means PROVIDING it is 
// not sold for profit without the authors written consent, and 
// providing that this notice and the authors name and all copyright 
// notices remains intact. If the source code in this file is used in 
// any commercial application then a statement along the lines of 
// "Portions copyright (c) Marcel Scherpenisse, 2000" must be included in 
// the startup banner, "About" box or printed documentation. An email 
// letting me know that you are using it would be nice as well.
//
// This file is provided "as is" with no expressed or implied warranty.
// The author accepts no liability for any damage/loss of business that
// this product may cause.
//
// Expect bugs!
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DynDialogItemEx.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

static UINT glb_nNextID = WM_USER;  // We got to start somewhere...

UINT GetNewUniqueID(void)
{
	glb_nNextID++;
	return glb_nNextID - 1;
}

CDynDialogItemEx::CDynDialogItemEx()
{
	m_eTypeControl = NOCONTROL;
	m_strClassName = _T("");
	m_dwStyle = 0;
	m_dwStyleEx = 0;
	m_strCaption = _T("");
	m_ControlID = 0;
	m_pData = NULL;
}

char* CDynDialogItemEx::GetClassNameByType(DLGITEMTEMPLATECONTROLS TypeControl)
{
	switch(TypeControl) {
	case BUTTON:
		return _T("BUTTON");
	case EDITCONTROL:
		return _T("EDIT");
	case STATICTEXT:
		return _T("STATIC");
	case LISTBOX:
		return _T("LISTBOX");
	case HSCROLL:
		return _T("SCROLLBAR");
	case COMBOBOX:
		return _T("COMBOBOX");
	case SPIN:
		return _T("msctls_updown32");
	case PROGRES:
		return _T("msctls_progress32");
	case SLIDER:
		return _T("msctls_trackbar32");
	case HOTKEY:
		return _T("msctls_hotkey32");
	case LISTCTRL:
		return _T("SysListView32");
	case TREECTRL:
		return _T("SysTreeView32");
	case TABCTRL:
		return _T("SysTabControl32");
	case ANIMATE:
		return _T("SysAnimate32");
	case RICHEDIT:
		return _T("RICHEDIT");
	case DATETIMEPICKER:
		return _T("SysDateTimePick32");
	case MONTHCALENDER:
		return _T("SysMonthCal32");
	case IPADRESS:
		return _T("SysIPAddress32");
	case COMBOBOXEX:
		return _T("ComboBoxEx32");
	}
	return _T("");
}

DLGITEMTEMPLATECONTROLS CDynDialogItemEx::GetClassTypeByName(LPCSTR lpszClassName)
{
	if (memcmp(lpszClassName, _T("BUTTON"), 6) == 0) {
		return BUTTON;
	}
	else if (memcmp(lpszClassName, _T("EDIT"), 4) == 0) {
		return EDITCONTROL;
	}
	else if (memcmp(lpszClassName, _T("STATIC"), 6) == 0) {
		return STATICTEXT;
	}
	else if (memcmp(lpszClassName, _T("LISTBOX"), 7) == 0) {
		return LISTBOX;
	}
	else if (memcmp(lpszClassName, _T("SCROLLBAR"), 9) == 0) {
		return HSCROLL;
	}
	else if (memcmp(lpszClassName, _T("COMBOBOX"), 8) == 0) {
		return COMBOBOX;
	}
	else if (memcmp(lpszClassName, _T("msctls_updown32"), 15) == 0) {
		return SPIN;
	}
	else if (memcmp(lpszClassName, _T("msctls_progress32"), 17) == 0) {
		return PROGRES;
	}
	else if (memcmp(lpszClassName, _T("msctls_trackbar32"), 17) == 0) {
		return SLIDER;
	}
	else if (memcmp(lpszClassName, _T("msctls_hotkey32"), 15) == 0) {
		return HOTKEY;
	}
	else if (memcmp(lpszClassName, _T("SysListView32"), 13) == 0) {
		return LISTCTRL;
	}
	else if (memcmp(lpszClassName, _T("SysTreeView32"), 13) == 0) {
		return TREECTRL;
	}
	else if (memcmp(lpszClassName, _T("SysTabControl32"), 15) == 0) {
		return TABCTRL;
	}
	else if (memcmp(lpszClassName, _T("SysAnimate32"), 12) == 0) {
		return ANIMATE;
	}
	else if (memcmp(lpszClassName, _T("RICHEDIT"), 8) == 0) {
		return RICHEDIT;
	}
	else if (memcmp(lpszClassName, _T("SysDateTimePick32"), 17) == 0) {
		return DATETIMEPICKER;
	}
	else if (memcmp(lpszClassName, _T("SysMonthCal32"), 13) == 0) {
		return MONTHCALENDER;
	}
	else if (memcmp(lpszClassName, _T("SysIPAddress32"), 14) == 0) {
		return IPADRESS;
	}
	else if (memcmp(lpszClassName, _T("ComboBoxEx32"), 12) == 0) {
		return COMBOBOXEX;
	}

	return NOCONTROL;
}

UINT CDynDialogItemEx::InitDialogItem(DLGITEMTEMPLATECONTROLS TypeControl,
											   DWORD dwStyle,
												DWORD dwExtendedStyle,
												LPRECT pRect,
												LPCTSTR lpszCaption,
												UINT nID /*= 0*/,
												void	*pData /*= NULL*/)
{
	m_eTypeControl = TypeControl;
	m_strClassName = GetClassNameByType(m_eTypeControl);
	m_dwStyle = dwStyle;
	m_dwStyleEx = dwExtendedStyle;
	m_Rect = pRect;
	m_strCaption = lpszCaption;
	m_pData = pData;
	if (nID == 0) {
		m_ControlID = ::GetNewUniqueID();
	}
	else {
		m_ControlID = nID;
	}
	return m_ControlID;
}

UINT CDynDialogItemEx::InitDialogItem(LPCSTR lpszClassName,
												DWORD dwStyle,
												DWORD dwExtendedStyle,
												LPRECT pRect,
												LPCTSTR lpszCaption, 
												UINT nID /*= 0*/,
												void	*pData /*= NULL*/)
{
	m_strClassName = lpszClassName;
	m_eTypeControl = GetClassTypeByName(lpszClassName);
	m_dwStyle = dwStyle;
	m_dwStyleEx = dwExtendedStyle;
	m_Rect = pRect;
	m_strCaption = lpszCaption;
	m_pData = pData;
	if (nID == 0) {
		m_ControlID = ::GetNewUniqueID();
	}
	else {
		m_ControlID = nID;
	}
	return m_ControlID;
}

BOOL CDynDialogItemEx::CreateEx(CWnd *pParent)
{
	//Conversion of Dialog units to screenunits
	CRect rect(m_Rect);
	((CDialog *)pParent)->MapDialogRect(&rect);

	return m_Wnd.CreateEx(m_dwStyleEx, m_strClassName, m_strCaption, m_dwStyle, rect, pParent, m_ControlID);
}

void CDynDialogItemEx::SetFont(CFont *pFont, BOOL bRedraw)
{
	m_Wnd.SetFont(pFont, bRedraw);
}

void CDynDialogItemEx::DoDataExchange(CDataExchange *pDX)
{
	if (m_pData != NULL) {
		switch(m_eTypeControl) {
		case BUTTON:
			if ((m_dwStyle & BS_AUTORADIOBUTTON) == BS_AUTORADIOBUTTON) {
				DDX_Radio(pDX, m_ControlID, *(int*)m_pData);
			}
			else if ((m_dwStyle & BS_AUTOCHECKBOX) == BS_AUTOCHECKBOX) {
				DDX_Check(pDX, m_ControlID, *(int*)m_pData);
			}
			else {
				DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			}
			break;
		case EDITCONTROL:
			DDX_Text(pDX, m_ControlID, *(CString*)m_pData);
			break;
		case STATICTEXT:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case LISTBOX:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case HSCROLL:
			DDX_Scroll(pDX, m_ControlID, *(int*)m_pData);
			break;
		case COMBOBOX:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case SPIN:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case PROGRES:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case SLIDER:
			DDX_Slider(pDX, m_ControlID, *(int*)m_pData);
			break;
		case HOTKEY:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case LISTCTRL:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case TREECTRL:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case TABCTRL:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case ANIMATE:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case RICHEDIT:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case DATETIMEPICKER:
			if ((m_dwStyle & DTS_TIMEFORMAT) == DTS_TIMEFORMAT) {
				DDX_DateTimeCtrl(pDX, m_ControlID, *(CTime*)m_pData);
			}
			else {
				DDX_DateTimeCtrl(pDX, m_ControlID, *(COleDateTime*)m_pData);
			}
			break;
		case MONTHCALENDER:
			DDX_MonthCalCtrl(pDX, m_ControlID, *(COleDateTime*)m_pData);
			break;
		case IPADRESS:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		case COMBOBOXEX:
			DDX_Control(pDX, m_ControlID, *(CWnd*)m_pData);
			break;
		}
	}
}
