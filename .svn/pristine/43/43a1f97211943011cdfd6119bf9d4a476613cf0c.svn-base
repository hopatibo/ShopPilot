// EinstSheet.h : Header-Datei
//
// Diese Klasse definiert ein benutzerdefiniertes modales Eigenschaftsblatt 
// CEinstSheet.
 
#ifndef __EinstSheet_H__
#define __EinstSheet_H__

#include "EinstAnwend.h"

class CItem;
class CIstoolDoc;

/////////////////////////////////////////////////////////////////////////////
// CEinstSheet

class CEinstSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CEinstSheet)

// Konstruktion
public:
	CEinstSheet(CIstoolDoc *d, CWnd* pWndParent = NULL);

// Attribute
public:
	CEinstAnwend m_PgAnwend;
	CEinstSonst m_PgSonst;
	CIstoolDoc *m_pdoc;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte Überschreibungen virtueller Funktionen
	//{{AFX_VIRTUAL(CEinstSheet)
	public:
	virtual int DoModal();
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~CEinstSheet();

// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CEinstSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein oder entfernt sie.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __EinstSheet_H__
