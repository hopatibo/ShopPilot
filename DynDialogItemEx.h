// DynDialogItemEx.h: interface for the CDynDialogItemEx class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DYNDIALOGITEMEX_H__CF5AF5E9_BD00_11D3_AA7C_0008C7083CA9__INCLUDED_)
#define AFX_DYNDIALOGITEMEX_H__CF5AF5E9_BD00_11D3_AA7C_0008C7083CA9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

typedef enum {
	NOCONTROL		= 0,
	BUTTON			= 0x0080,
	EDITCONTROL		= 0x0081,
	STATICTEXT		= 0x0082,
	LISTBOX			= 0x0083,
	HSCROLL			= 0x0084,
	COMBOBOX			= 0x0085,
	SPIN,
	PROGRES,
	SLIDER,
	HOTKEY,
	LISTCTRL,
	TREECTRL,
	TABCTRL,
	ANIMATE,
	RICHEDIT,
	DATETIMEPICKER,
	MONTHCALENDER,
	IPADRESS,
	COMBOBOXEX
}DLGITEMTEMPLATECONTROLS;

class CDynDialogItemEx  
{
public:
	void SetFont( CFont* pFont, BOOL bRedraw = TRUE );
	virtual void DoDataExchange(CDataExchange* pDX);
	CDynDialogItemEx();
	UINT InitDialogItem(DLGITEMTEMPLATECONTROLS TypeControl,
								DWORD dwStyle,
								DWORD dwExtendedStyle,
								LPRECT pRect,
								LPCTSTR lpszCaption, 
								UINT nID = 0,
								void	*pData = NULL);
	UINT InitDialogItem(LPCSTR lpszClassName,
								DWORD dwStyle,
								DWORD dwExtendedStyle,
								LPRECT pRect,
								LPCTSTR lpszCaption, 
								UINT nID = 0,
								void	*pData = NULL);
	BOOL CreateEx(CWnd *pParent);
protected:
	char* GetClassNameByType(DLGITEMTEMPLATECONTROLS TypeControl);

protected:
	DLGITEMTEMPLATECONTROLS GetClassTypeByName(LPCSTR lpszClassName);
	CWnd							m_Wnd;

	CString						m_strClassName;
	DLGITEMTEMPLATECONTROLS	m_eTypeControl;
	UINT							m_ControlID;
	UINT							m_dwStyle;
	UINT							m_dwStyleEx;
	CRect							m_Rect;
	CString						m_strCaption;
	void							*m_pData;
};

#endif // !defined(AFX_DYNDIALOGITEMEX_H__CF5AF5E9_BD00_11D3_AA7C_0008C7083CA9__INCLUDED_)
