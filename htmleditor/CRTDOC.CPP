
//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// CrtDoc.cpp : implementation of the CCEditDoc class
//

#include "stdafx.h"
#include "CEdit.h"

#include "CrtDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCEditDoc

IMPLEMENT_DYNCREATE(CCEditDoc, CDocument)

BEGIN_MESSAGE_MAP(CCEditDoc, CDocument)
	//{{AFX_MSG_MAP(CCEditDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCEditDoc construction/destruction

CCEditDoc::CCEditDoc()
{
	// TODO: add one-time construction code here

}

CCEditDoc::~CCEditDoc()
{
}

BOOL CCEditDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CCEditDoc serialization

void CCEditDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CCEditDoc diagnostics

#ifdef _DEBUG
void CCEditDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CCEditDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCEditDoc commands
