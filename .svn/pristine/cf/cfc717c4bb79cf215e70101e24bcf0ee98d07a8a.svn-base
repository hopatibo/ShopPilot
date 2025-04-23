#if !defined(AFX_NEUESLAYOUTDLG_H__4A8BDA20_4600_11D3_BE60_8D10D42DEC46__INCLUDED_)
#define AFX_NEUESLAYOUTDLG_H__4A8BDA20_4600_11D3_BE60_8D10D42DEC46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NeuesLayoutDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld NeuesLayoutDlg 

class CShop;
class CIstoolDoc;
 
class NeuesLayoutDlg : public CDialog
{
// Konstruktion
public:
	void DoSave();
	NeuesLayoutDlg(CIstoolDoc *d ,CWnd* pParent = NULL);   // Standardkonstruktor
	int selected_layout;
	CImageList myImageList_N;
	CShop *myshop;
	CIstoolDoc *pd;

	CBitmap bitBoth, bitLeft, bitRight, bitNone;
// Dialogfelddaten
	//{{AFX_DATA(NeuesLayoutDlg)
	enum { IDD = IDD_NEUESLAYOUT };
	CString	m_text;
	BOOL	m_namenaendern;
	int		m_textaendern;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(NeuesLayoutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(NeuesLayoutDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnClickLayout(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpeichernunter();
	afx_msg void OnCheck1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio2();
	afx_msg void OnBnClickedRadio3();
	afx_msg void OnBnClickedRadio4();
	afx_msg void OnBnClickedBtnHinweise();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_NEUESLAYOUTDLG_H__4A8BDA20_4600_11D3_BE60_8D10D42DEC46__INCLUDED_
