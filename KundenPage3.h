#if !defined(AFX_KUNDENPAGE3_H__69C491C5_EAB1_11D3_8D42_004854639876__INCLUDED_)
#define AFX_KUNDENPAGE3_H__69C491C5_EAB1_11D3_8D42_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// KundenPage3.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CKundenPage3 
class CIstoolDoc;
#include "PropertyPageExt.h"

class CKundenSheet;

class CKundenPage3 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CKundenPage3)

// Konstruktion
public:
	BOOL MussFelderOk();
	CKundenPage3();
	~CKundenPage3();
	void ResizeCtrls(int width,int height);
	CIstoolDoc* m_pdoc;
	void SaveData();
	void SetData();

	void EnableDialog(BOOL show);

	CArray <int,int> m_subcatids;
	void Updatelistbox();

// Dialogfelddaten
	//{{AFX_DATA(CKundenPage3)
	enum { IDD = IDD_KUNDENZUGANG };
	CComboBox	m_haendler;
	CComboBox	m_subcat;
	CString	m_login;
	CString	m_password;
	CString	m_kundennr;
	//}}AFX_DATA

	//int m_subcatid;
	int m_haendlerid;
	int m_ctype;

	CKundenSheet *m_ps;

// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CKundenPage3)
	public:
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CKundenPage3)
	afx_msg void OnChange();
	afx_msg void OnCloseSubcatCombo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CComboBox ctypectrl;
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedBtnSetnewpwd();
};


#include "vpelistctrl.h"
#include "catobj.h"
#include "PropertyPageExt.h"
#include "afxwin.h"

class CKundenSheet;

class CKundenPage4 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CKundenPage4)

// Konstruktion
public:
	BOOL m_bLoaded;

	void BuildBufferFromCtrl();
	void SetInitialBuffer();
	void EnableDialog(BOOL show);
	BOOL IsModified();
	void SaveData();

	CKundenPage4();
	~CKundenPage4();
	void ResizeCtrls(int width,int height);

	CNVBuffer* m_pBuffer;
	CKundenSheet *m_ps;

	CUserData *usr;
	CIstoolDoc* m_pdoc;
// Dialogfelddaten
	//{{AFX_DATA(CKundenPage4)
	enum { IDD = IDD_KUNDENBENUTZDEF };
	CVpeListCtrl m_list1;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CKundenPage4)
	public:
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CKundenPage4)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};






//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_KUNDENPAGE3_H__69C491C5_EAB1_11D3_8D42_004854639876__INCLUDED_
