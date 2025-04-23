#if !defined(AFX_OrderZAAusw_H__3CA1A344_7152_4C12_B84A_B47BC0FF5ADB__INCLUDED_)
#define AFX_OrderZAAusw_H__3CA1A344_7152_4C12_B84A_B47BC0FF5ADB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OrderZAAusw.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderZAAusw 

class CLieferzone;
class CAufschlag;
class CAufschlagList;

class COrderZAAusw : public CDialog
{
// Konstruktion
public:
	COrderZAAusw(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(COrderZAAusw)
	enum { IDD = IDD_ORDER_LZ_AUSW };
	CCheckListBox	m_checklist;
	//}}AFX_DATA

   CAufschlagList *zahlarten;
   CLieferzone *zone;
	   
	// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderZAAusw)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderZAAusw)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_OrderZAAusw_H__3CA1A344_7152_4C12_B84A_B47BC0FF5ADB__INCLUDED_
