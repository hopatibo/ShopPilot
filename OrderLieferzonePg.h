#include "afxcmn.h"
#if !defined(AFX_ORDERLieferzonePg_H__0B548451_219C_11D4_8D6A_004854639876__INCLUDED_)
#define AFX_ORDERLieferzonePg_H__0B548451_219C_11D4_8D6A_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OrderLieferzonePg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderLieferzonePg 
#include "resize.h"

class CIstoolDoc;
class CLieferzone;

class COrderLieferzonePg : public CResizePropertyPage
{
// Konstruktion
public:
	COrderLieferzonePg(CIstoolDoc *p, CWnd* pParent = NULL);   // Standardkonstruktor
	int InsertLieferzone(CLieferzone* pauf, int index);
// Dialogfelddaten
	//{{AFX_DATA(COrderLieferzonePg)
	enum { IDD = IDD_ORDER_LIEFERZONEN };
	//CListBox	m_lieferzonen;
	//}}AFX_DATA

	CIstoolDoc *pdoc;
	int index;
	int TestHaendlerAufschlag(int aid);
	void FillListbox(int selItem);
	void InitLZ(CLieferzone *plz, COleCurrency zuschlag,COleCurrency zkzuschlag,
		        CString bezeichnung, CString anzeige,int lzid);

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderLieferzonePg)
	public:
	virtual void OnOK();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderLieferzonePg)
	afx_msg void OnBearbeiten();
	afx_msg void OnNeu();
	afx_msg void OnLoeschen();
	afx_msg void OnZahlart();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeZahlungsarten();
	afx_msg void OnGoauf();
	afx_msg void OnGoab();
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonGewichtsklassen();
	CListCtrl m_ctrlList;
//	afx_msg void OnHdnItemchangedListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult);
//	afx_msg void OnNMRdblclkListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnItemchangedListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedImport();
	afx_msg void OnHdnItemclickListZahlungsarten(NMHDR *pNMHDR, LRESULT *pResult);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ORDERZAHLUNGSKPG_H__0B548451_219C_11D4_8D6A_004854639876__INCLUDED_
