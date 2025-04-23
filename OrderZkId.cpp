// OrderZkId.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderZkId.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderZkId 


COrderZkId::COrderZkId(CWnd* pParent /*=NULL*/)
	: CDialog(COrderZkId::IDD, pParent)
{
	//{{AFX_DATA_INIT(COrderZkId)
	m_id = 0;
	//}}AFX_DATA_INIT
}


void COrderZkId::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderZkId)
	DDX_Text(pDX, IDC_KTEXT, m_id);
	DDV_MinMaxInt(pDX, m_id, 1, 10000);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COrderZkId, CDialog)
	//{{AFX_MSG_MAP(COrderZkId)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderZkId 
