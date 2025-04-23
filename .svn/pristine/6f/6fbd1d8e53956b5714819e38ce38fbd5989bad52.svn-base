// FlatHeaderFiledsDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "catattrib.h"

#include "FlatHeaderFiledsDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFlatHeaderFiledsDlg 


CFlatHeaderFiledsDlg::CFlatHeaderFiledsDlg(CCatAttribNameList *c, CWnd* pParent /*=NULL*/)
	: CDialog(CFlatHeaderFiledsDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFlatHeaderFiledsDlg)
	//}}AFX_DATA_INIT
	cols = c;
}

CFlatHeaderFiledsDlg::~CFlatHeaderFiledsDlg() {

}

void CFlatHeaderFiledsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFlatHeaderFiledsDlg)
	DDX_Control(pDX, IDC_LIST, m_checklist);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFlatHeaderFiledsDlg, CDialog)
	//{{AFX_MSG_MAP(CFlatHeaderFiledsDlg)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CFlatHeaderFiledsDlg 

BOOL CFlatHeaderFiledsDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	

	int i =0;
	POSITION p = cols->GetHeadPosition();
	while (p) {
		CCatAttribName *an = cols->GetAt(p);
		i = m_checklist.AddString(an->name);
		int k = 0;
		while (mp_arrayHdrItemEx->GetUpperBound() >= k) {
				INT iItem = hdr->OrderToIndex(k);
				TCHAR szText[FLATHEADER_TEXT_MAX];	
				HDITEM hditem;
				hditem.mask = HDI_WIDTH|HDI_FORMAT|HDI_TEXT|HDI_IMAGE|HDI_BITMAP;
				hditem.pszText = szText;
				hditem.cchTextMax = sizeof(szText);
				hdr->GetItem(iItem, &hditem);
				if (szText == an->name) m_checklist.SetCheck(i,1);
				++k;
		}
		cols->GetNext(p);
	}

	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}



int CFlatHeaderFiledsDlg::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	return 0;
}

void CFlatHeaderFiledsDlg::OnOK() 
{
	hdr->ChangeCtrl(&m_checklist);	
	CDialog::OnOK();
}
