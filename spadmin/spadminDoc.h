// SPAdminDoc.h : Schnittstelle der Klasse CSPAdminDoc
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_SPADMINDOC_H__49877242_A37E_4ADD_88CA_65E2453143BA__INCLUDED_)
#define AFX_SPADMINDOC_H__49877242_A37E_4ADD_88CA_65E2453143BA__INCLUDED_

#include "AdmUserList.h"	// Hinzugefügt von der Klassenansicht
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "AdmUserList.h"

class CSPAdminView;

class CSPAdminDoc : public CDocument
{
protected: // Nur aus Serialisierung erzeugen
	CSPAdminDoc();
	DECLARE_DYNCREATE(CSPAdminDoc)

// Attribute
public:

// Operationen
public:

// Überladungen
	// Vom Klassenassistenten generierte Überladungen virtueller Funktionen
	//{{AFX_VIRTUAL(CSPAdminDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	//}}AFX_VIRTUAL

// Implementierung
public:
	CSPAdminView* m_pView;
	CAdmUserList m_UserList;
	virtual ~CSPAdminDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generierte Message-Map-Funktionen
protected:
	//{{AFX_MSG(CSPAdminDoc)
		// HINWEIS - An dieser Stelle werden Member-Funktionen vom Klassen-Assistenten eingefügt und entfernt.
		//    Innerhalb dieser generierten Quelltextabschnitte NICHTS VERÄNDERN!
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // !defined(AFX_SPADMINDOC_H__49877242_A37E_4ADD_88CA_65E2453143BA__INCLUDED_)
