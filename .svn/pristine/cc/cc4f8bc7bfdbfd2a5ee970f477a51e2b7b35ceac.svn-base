#if !defined(AFX_ORDERLZAUSW_H__3CA1A344_7152_4C12_B84A_B47BC0FF5ADB__INCLUDED_)
#define AFX_ORDERLZAUSW_H__3CA1A344_7152_4C12_B84A_B47BC0FF5ADB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OrderLZAusw.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderLZAusw 

class CLieferzone;
class CAufschlag;
class CLieferzoneList;

class COrderLZAusw : public CDialog
{
// Konstruktion
public:
	COrderLZAusw(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(COrderLZAusw)
	enum { IDD = IDD_ORDER_LZ_AUSW };
	CCheckListBox	m_checklist;
	//}}AFX_DATA

   CLieferzoneList *zones;
   CAufschlag *auf;
	   
	// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderLZAusw)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderLZAusw)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedAllean();
	afx_msg void OnBnClickedAlleaus();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ORDERLZAUSW_H__3CA1A344_7152_4C12_B84A_B47BC0FF5ADB__INCLUDED_
