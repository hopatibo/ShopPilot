// SPAdminDoc.cpp : Implementierung der Klasse CSPAdminDoc
//

#include "stdafx.h"
#include "SPAdmin.h"

#include "SPAdminDoc.h"
#include "SPAdminView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSPAdminDoc

IMPLEMENT_DYNCREATE(CSPAdminDoc, CDocument)

BEGIN_MESSAGE_MAP(CSPAdminDoc, CDocument)
	//{{AFX_MSG_MAP(CSPAdminDoc)
		// HINWEIS - Hier werden Mapping-Makros vom Klassen-Assistenten eingefügt und entfernt.
		//    Innerhalb dieser generierten Quelltextabschnitte NICHTS VERÄNDERN!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSPAdminDoc Konstruktion/Destruktion

CSPAdminDoc::CSPAdminDoc()
{
	// ZU ERLEDIGEN: Hier Code für One-Time-Konstruktion einfügen

}

CSPAdminDoc::~CSPAdminDoc()
{
}

BOOL CSPAdminDoc::OnNewDocument()
{

	SetTitle("sp-privileges.is2");
	SetPathName("sp-privileges.is2",FALSE);

	if (!CDocument::OnNewDocument())
		return FALSE;

	// ZU ERLEDIGEN: Hier Code zur Reinitialisierung einfügen
	// (SDI-Dokumente verwenden dieses Dokument)

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CSPAdminDoc Serialisierung

void CSPAdminDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		m_UserList.Serialize(ar);
	}
	else
	{
		m_UserList.Serialize(ar);
	}
}

/////////////////////////////////////////////////////////////////////////////
// CSPAdminDoc Diagnose

#ifdef _DEBUG
void CSPAdminDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CSPAdminDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSPAdminDoc Befehle

BOOL CSPAdminDoc::OnSaveDocument(LPCTSTR lpszPathName) 
{
		
	return CDocument::OnSaveDocument(lpszPathName);
}

BOOL CSPAdminDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{
	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;
	
	ASSERT(m_pView);
	m_pView->RedrawList();
	
	return TRUE;
}
