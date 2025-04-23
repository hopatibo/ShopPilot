#if !defined(AFX_TABDLG_H__90BADF00_3677_437A_8E2E_1EFBE981098B__INCLUDED_)
#define AFX_TABDLG_H__90BADF00_3677_437A_8E2E_1EFBE981098B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CTabDlg 
class CShop;
class CIstoolDoc;
//#include "webbrowser2.h"
#include "htmlview.h"

class CTabDlg : public CDialog
{
// Konstruktion
public:
	void ShowNoPreview();
	CString GetFullPath(CString strPath);
	void DrawMessage(CString message);
	CString ConvSlashesToBackslashes(CString str);
	void LoadCurTemplate();
	void ShowPreview();
	BOOL CheckTemplate();
	void LoadTemplate(CString dir);
	CTabDlg(CShop* pShop, CIstoolDoc* pDoc, CWnd* pParent = NULL);   // Standardkonstruktor

	CShop*			m_pShop;
	CIstoolDoc*		m_pDoc;
	CString			m_strTempDir,
					m_strCurTemp;
	CStringList		m_lTemplates;
	BOOL			m_bFirstTemplate;
	CString			m_strPreview;
	CRect			m_rBrowser;

	CString		m_fileTab_left, 
				m_fileTab_left_a, 
				m_fileTab_topleft,
				m_fileTab_topleft_a,
				m_fileTab_top,
				m_fileTab_top_a,
				m_fileTab_topright,
				m_fileTab_topright_a,
				m_fileTab_right,
				m_fileTab_right_a;
	CString		m_strTabBgcolor,
				m_strTabBgcolor_a,
				m_strTabFontname,
				m_strTabFontname_a,
				m_strTabFontsize,
				m_strTabFontsize_a,
				m_strTabFontcolor,
				m_strTabFontcolor_a,
				m_strTabHeight,
				m_strTabWidthLeft,
				m_strTabWidthRight;

	

// Dialogfelddaten
	enum { IDD = IDD_TAB_DLG };
	CComboBox	m_comboTemps;
	//CWebBrowser2 m_Browser;
	CHTMLView* m_pBrowser;	

// Überschreibungen
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	
// Implementierung
protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnCloseupComboTemplates();
	afx_msg void OnSelchangeComboTemplates();
	virtual void OnOK();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
protected:
	
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_TABDLG_H__90BADF00_3677_437A_8E2E_1EFBE981098B__INCLUDED_
