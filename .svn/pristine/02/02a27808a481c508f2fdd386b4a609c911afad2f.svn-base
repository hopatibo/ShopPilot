#if !defined(AFX_ItemExPage1_H__B5D1F6E6_5EE3_11D4_8D97_004854639876__INCLUDED_)
#define AFX_ItemExPage1_H__B5D1F6E6_5EE3_11D4_8D97_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ItemExPage1.h : Header-Datei
//
#include "PropertyPageExt.h"

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CItemExPage1 
class CItem;
class CIstoolDoc;
class CSubItem;
class CCatAttribData;
class CItemExSheet;

class CItemExPage1 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemExPage1)

// Konstruktion
public:
	void ResizeCtrls(int width,int height);
	CItemExPage1();   // Standardkonstruktor
	void EnableDialog(BOOL show);

// Dialogfelddaten
	//{{AFX_DATA(CItemExPage1)
	enum { IDD = IDD_ITEMEX_PAGE1 };
	BOOL	m_nichtanzeigen;
	BOOL	m_orginalbenutzen;
	CString	m_preis;
	CString	m_stafp1;
	CString	m_stafp2;
	CString	m_stafp3;
	CString	m_stafp4;
	CString	m_stafm1;
	CString	m_stafm2;
	CString	m_stafm3;
	CString	m_stafm4;
	CString	m_bestellnr;
	//}}AFX_DATA

	CIstoolDoc *m_pdoc;
	CItem      *item;
	CItemExSheet *m_ps;


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CItemExPage1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemExPage1)
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	virtual BOOL OnInitDialog();
	afx_msg void OnChange();
	afx_msg void OnNichtanzeigen();
	afx_msg void OnOrignalbenutzen();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


#include "vpelistctrl.h"
#include "CatObj.h"	// Hinzugefügt von der Klassenansicht


// Benutzerdefinierte Datenfelder
class CItemExPage2 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemExPage2)

// Konstruktion
public:
	BOOL m_bLoaded;
	void BuildBufferFromCtrl();
	void SetInitialBuffer();
	void SaveData();
	void ResizeCtrls(int width,int height);
	CItemExPage2();
	~CItemExPage2();
	void EnableDialog(BOOL show);
	BOOL IsModified();
	CItem *item;
	CItemExSheet *m_ps;

	CNVBuffer* m_pBuffer;

// Dialogfelddaten
	//{{AFX_DATA(CItemPage6)
	enum { IDD = IDD_ARTIKELBENUTZDEF };
	CVpeListCtrl m_list1;
	//}}AFX_DATA

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CItemExPage2)
	public:
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemExPage2)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


// Varianten
class CItemExPage3 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CItemExPage3)

// Konstruktion
public:
	void EnableDialog(BOOL show);
	
	void insertSubItem(CSubItemEx * it, int position, CString id);
	void ResizeCtrls(int width,int height);
	CItemExPage3();
	~CItemExPage3();

	CItem *item;
	CItemExSheet *m_ps;

// Dialogfelddaten
	//{{AFX_DATA(CItemExPage3)
	enum { IDD = IDD_ARTIKELVAREX };
	CListCtrl m_list1;
	//}}AFX_DATA

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CItemExPage3)
	public:
	virtual void OnOK();
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemExPage3)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnNMDblclkList1(NMHDR *pNMHDR, LRESULT *pResult);
};

#endif // AFX_ItemExPage1_H__B5D1F6E6_5EE3_11D4_8D97_004854639876__INCLUDED_











