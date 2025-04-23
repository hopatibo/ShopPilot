// KundenFilterDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "KundenFilterDlg.h"
#include "FilterObj.h"
#include "catobj.h"
#include "catattrib.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CKundenFilterDlg 



CKundenFilterDlg::CKundenFilterDlg(CKundenFilter *f, CWnd* pParent /*=NULL*/)
	: CDialog(CKundenFilterDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CKundenFilterDlg)
	m_filtername = _T("");
	m_val1 = _T("");
	m_val2 = _T("");
	m_val3 = _T("");
	//}}AFX_DATA_INIT
	pf = f;
}


void CKundenFilterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CKundenFilterDlg)
	DDX_Control(pDX, IDC_VERKUEPF, m_verknuepf);
	DDX_Control(pDX, IDC_OP3, m_op3);
	DDX_Control(pDX, IDC_OP2, m_op2);
	DDX_Control(pDX, IDC_OP1, m_op1);
	DDX_Control(pDX, IDC_FELD3, m_feld3);
	DDX_Control(pDX, IDC_FELD2, m_feld2);
	DDX_Control(pDX, IDC_FELD1, m_feld1);
	DDX_Text(pDX, IDC_FILTERNAME, m_filtername);
	DDX_Text(pDX, IDC_VAL1, m_val1);
	DDX_Text(pDX, IDC_VAL2, m_val2);
	DDX_Text(pDX, IDC_VAL3, m_val3);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CKundenFilterDlg, CDialog)
	//{{AFX_MSG_MAP(CKundenFilterDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CKundenFilterDlg 

void CKundenFilterDlg::OnOK() 
{
	UpdateData();
	
	pf->name  = m_filtername;
	pf->Wort1 = m_val1;
	pf->Wort2 = m_val2;
	pf->Wort3 = m_val3;

	pf->mode1 = (CKundenFilter::comparemode) m_op1.GetItemData(m_op1.GetCurSel());
	pf->mode2 = (CKundenFilter::comparemode) m_op1.GetItemData(m_op2.GetCurSel());
	pf->mode3 = (CKundenFilter::comparemode) m_op1.GetItemData(m_op3.GetCurSel());
	
	pf->operation = (CKundenFilter::opmode) m_verknuepf.GetItemData(m_verknuepf.GetCurSel());

	int i1 = m_feld1.GetItemData(m_feld1.GetCurSel());
	int k = 0;
	POSITION pan = CUserData::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
		if (i1 == k) {
			pf->Field1 = an->name;
			break;
		}
		++k;
		CUserData::extra_attrib_name.GetNext(pan);
	}
	
	i1 = m_feld2.GetItemData(m_feld2.GetCurSel());
	k = 0;
	pan = CUserData::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
		if (i1 == k) {
			pf->Field2 = an->name;
			break;
		}
		++k;
		CUserData::extra_attrib_name.GetNext(pan);
	}

	i1 = m_feld3.GetItemData(m_feld3.GetCurSel());
	k = 0;
	pan = CUserData::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
		if (i1 == k) {
			pf->Field3 = an->name;
			break;
		}
		++k;
		CUserData::extra_attrib_name.GetNext(pan);
	}

	CDialog::OnOK();
}

BOOL CKundenFilterDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_filtername = pf->name;

	m_val1 = pf->Wort1;
	m_val2 = pf->Wort2;
	m_val3 = pf->Wort3;

	SetBox(&m_op1,"inaktiv;gleich;ungleich;Teil von;kein Teil von;beginnt mit;leer;nicht leer;");
	SetBox(&m_op2,"inaktiv;gleich;ungleich;Teil von;kein Teil von;beginnt mit;leer;nicht leer;");
	SetBox(&m_op3,"inaktiv;gleich;ungleich;Teil von;kein Teil von;beginnt mit;leer;nicht leer;");

	SetBox(&m_verknuepf,"und;oder");
	Select(&m_verknuepf,pf->operation);

	CString fields;
	POSITION pan = CUserData::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(pan);
		fields += an->name + ";";
		CUserData::extra_attrib_name.GetNext(pan);
	}
	SetBox(&m_feld1,fields);
	SetBox(&m_feld2,fields);
	SetBox(&m_feld3,fields);

	m_feld1.SelectString(0,pf->Field1);
	m_feld2.SelectString(0,pf->Field2);
	m_feld3.SelectString(0,pf->Field3);

	Select(&m_op1,pf->mode1);
	Select(&m_op2,pf->mode2);
	Select(&m_op3,pf->mode3);
	
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}



void CKundenFilterDlg::Select(CComboBox* c, int i) {

	int count = c->GetCount();
	int index = 0;
	while (index <= count) {
		if ((int) c->GetItemData(index) == i) {
			c->SetCurSel(index);
			break;
		}
		++index;
	}
}




void CKundenFilterDlg::SetBox(CComboBox* c, CString list) {

	int count = 0;
	int start = 0;
	while (start >= 0) {
		CString tok;
		int newstart = list.Find(";",start);
		if (newstart > 0) {
			tok = list.Mid(start,newstart-start);
			start = newstart+1;
		} else {
			tok = list.Mid(start,list.GetLength()-start);
			start = -1;
		}
		int index = c->AddString(tok);
		c->SetItemData(index,count);
		++count;
	}
}
