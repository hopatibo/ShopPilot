#if !defined(AFX_ORDERZKID_H__740C21E8_2EAD_4DDA_BCBC_29427C85A032__INCLUDED_)
#define AFX_ORDERZKID_H__740C21E8_2EAD_4DDA_BCBC_29427C85A032__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OrderZkId.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderZkId 

class COrderZkId : public CDialog
{
// Konstruktion
public:
	COrderZkId(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(COrderZkId)
	enum { IDD = IDD_ORDER_ZKID_DLG };
	int		m_id;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderZkId)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderZkId)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ORDERZKID_H__740C21E8_2EAD_4DDA_BCBC_29427C85A032__INCLUDED_
