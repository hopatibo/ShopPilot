// SubcatIDChange.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SubcatIDChange.h"


// CSubcatIDChange-Dialogfeld

IMPLEMENT_DYNAMIC(CSubcatIDChange, CDialog)
CSubcatIDChange::CSubcatIDChange(CWnd* pParent /*=NULL*/)
	: CDialog(CSubcatIDChange::IDD, pParent)
	, m_subcatid(0)
{
}

CSubcatIDChange::~CSubcatIDChange()
{
}

void CSubcatIDChange::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SUBCATID, m_subcatid);
	DDV_MinMaxInt(pDX, m_subcatid, 1, 10000);
}


BEGIN_MESSAGE_MAP(CSubcatIDChange, CDialog)
END_MESSAGE_MAP()


// CSubcatIDChange-Meldungshandler
