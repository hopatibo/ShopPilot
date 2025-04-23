#if !defined(AFX_ORDERZAHLUNGSKPG_H__0B548451_219C_11D4_8D6A_004854639876__INCLUDED_)
#define AFX_ORDERZAHLUNGSKPG_H__0B548451_219C_11D4_8D6A_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OrderZahlungskPg.h : Header-Datei
//
#include "afxcmn.h"
/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderZahlungskPg 
#include "resize.h"

class CIstoolDoc;


class COrderZahlungskPg : public CResizePropertyPage
{
// Konstruktion
public:
	COrderZahlungskPg(CIstoolDoc *p, CWnd* pParent = NULL);   // Standardkonstruktor
	//CListBox	m_zahlungsarten;
// Dialogfelddaten
	//{{AFX_DATA(COrderZahlungskPg)
	enum { IDD = IDD_ORDER_ZAHLUNGSK };
	
	//}}AFX_DATA

	CIstoolDoc *pdoc;
	int index;
	int TestHaendlerAufschlag(int aid);
	void FillListbox(int selItem);
	CString GetText(CAufschlag * auf);

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderZahlungskPg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderZahlungskPg)
	afx_msg void OnBearbeiten();
	afx_msg void OnNeu();
	afx_msg void OnLoeschen();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeZahlungsarten();
	afx_msg void OnGoauf();
	afx_msg void OnGoab();
	afx_msg void OnPaint();
	afx_msg void OnLieferzone();
	afx_msg void OnAendern();
	afx_msg void OnDblclkZahlungsarten();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedLanguage();
	CListCtrl m_ctrlList;
	int InsertAufschlag(CAufschlag* pauf, int index = -1);
	afx_msg void OnLvnItemchangedListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedPaypal();
	afx_msg void OnBnClickedSuew();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ORDERZAHLUNGSKPG_H__0B548451_219C_11D4_8D6A_004854639876__INCLUDED_
