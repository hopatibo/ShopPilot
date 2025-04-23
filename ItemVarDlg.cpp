// ItemVarDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ItemVarDlg.h"
#include "CatObj.h"
#include "CatAttrib.h"
#include "shop.h"
#include "istooldoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CItemVarDlg 


CItemVarDlg::CItemVarDlg(CSubItem *asi, CWnd* pParent /*=NULL*/)
	: CResizeDialog(CItemVarDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CItemVarDlg)
	//}}AFX_DATA_INIT
	m_si = asi;
}


void CItemVarDlg::DoDataExchange(CDataExchange* pDX)
{
	CResizeDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemVarDlg)
	DDX_Control(pDX, IDC_SUBITEMATRIBS, m_subitemattribs);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CItemVarDlg, CResizeDialog)
	//{{AFX_MSG_MAP(CItemVarDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CItemVarDlg 


BOOL CItemVarDlg::OnInitDialog() 
{
	CResizeDialog::OnInitDialog();

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition
	SetResize(IDC_SUBITEMATRIBS, SZ_RESIZE(1));
	SetResize(IDOK, SZ_HORREPOS(1));
	SetResize(IDCANCEL, SZ_HORREPOS(1));

	CResizeDialog::LoadPlacement(this);	
	
	m_subitemattribs.m_VorlagenVerz = pISTOOLDOC->m_shop.m_Catalog;
	m_subitemattribs.Initial("Name", 85, "Wert",282);

	POSITION p = CItem::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *ab = CItem::extra_attrib_name.GetAt(p);
		OPERATION_TYPE type = FPSPROPERTYITEMTYPE_TEXT;
		if (ab->use_in_subitems) {
			switch (ab->datatype) {
			case CCatAttribName::BDD_TEXTNUM:	type = FPSPROPERTYITEMTYPE_TEXT; break;
			case CCatAttribName::BDD_FILEHTML:	type = FPSPROPERTYITEMTYPE_FILE_HTML; break;
			case CCatAttribName::BDD_FILEIMG:	type = FPSPROPERTYITEMTYPE_FILE_IMG; break;
			case CCatAttribName::BDD_FILEMEDIA:	type = FPSPROPERTYITEMTYPE_FILE_MEDIA; break;
			case CCatAttribName::BDD_DATE:		type = FPSPROPERTYITEMTYPE_DATE; break;
			case CCatAttribName::BDD_TEXTLONG:	type = FPSPROPERTYITEMTYPE_TEXTLONG; break;
			default: type = FPSPROPERTYITEMTYPE_TEXT; break;
			}
			m_subitemattribs.AddItem(ab->name,m_si->GetDatabyName(ab->name),type); 
		}

		CItem::extra_attrib_name.GetNext(p);
	}

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CItemVarDlg::OnOK() 
{

	int dummy_index = 0;
	OPERATION_TYPE dummy_op_type;
	void *dummy_ptr;
	CString data;

	dummy_index = 0;
	m_subitemattribs.FindData(DN_ARTIKEL,dummy_index,dummy_op_type,data,dummy_ptr,dummy_ptr);
	m_si->setIdNr(data);

	dummy_index = 0;
	m_subitemattribs.FindData(DN_PREIS,dummy_index,dummy_op_type,data,dummy_ptr,dummy_ptr);
	m_si->SetPrice(data);

	dummy_index = 0;
	m_subitemattribs.FindData(DN_BESCHR,dummy_index,dummy_op_type,data,dummy_ptr,dummy_ptr);
	m_si->setDescription(data);


	POSITION p = m_si->extra_attrib_data.GetHeadPosition();
	while (p) {
		CCatAttribData *ad = m_si->extra_attrib_data.GetAt(p);
		if (ad->np->use_in_subitems) {
			dummy_index = 0;
			m_subitemattribs.FindData(ad->np->name,dummy_index,dummy_op_type,data,dummy_ptr,dummy_ptr);
			ad->SetValue(data,m_si);
		}
		m_si->extra_attrib_data.GetNext(p);
	}

	CResizeDialog::SavePlacement(this);
	CResizeDialog::OnOK();
}

