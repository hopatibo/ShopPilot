// PageDDDlg.cpp : implementation file
//

#include "stdafx.h"
#include "istool.h"
#include "Util.h"
#include "FileDialogs.h"
#include "pilotini.h"

#include "CatObj.h"
#include "IstoolDoc.h"
#include <stdio.h>
#include <process.h>
#include "pagebdddlgsub.h"
#include "CatAttrib.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPageBDDDlgSub dialog


CPageBDDDlgSub::CPageBDDDlgSub(CPage* p,CIstoolDoc* d,int myID, CWnd* pParent /*=NULL*/)
	: CPropertyPage(myID)
{
	myIDD = myID;
	page = p->pageexroot;
	m_list1.SetModifiedFlag(&m_bLoaded);

}


void CPageBDDDlgSub::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_list1);
}


BEGIN_MESSAGE_MAP(CPageBDDDlgSub, CPropertyPage)
	//{{AFX_MSG_MAP(CPageBDDDlgSub)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPageBDDDlgSub message handlers


BOOL CPageBDDDlgSub::OnInitDialog() {
	CDialog::OnInitDialog();
	m_list1.m_VorlagenVerz = m_VorlagenVerz;
	m_list1.Initial("Name", 90, "Wert", 280);
	int i = 0;
	POSITION pp = page->extra_attrib_data.GetHeadPosition();
	while(pp) {
		CCatAttribData* ad = page->extra_attrib_data.GetAt(pp);
		if (ad->np->datatype == CCatAttribName::BDD_TEXTNUM)
			m_list1.AddItem(ad->np->name,ad->GetValue(),FPSPROPERTYITEMTYPE_TEXT,NULL,ad);
        if (ad->np->datatype == CCatAttribName::BDD_FILEHTML)
			m_list1.AddItem(ad->np->name,ad->GetValue(),FPSPROPERTYITEMTYPE_FILE_HTML,NULL,ad);
        if (ad->np->datatype == CCatAttribName::BDD_FILEIMG)
			m_list1.AddItem(ad->np->name,ad->GetValue(),FPSPROPERTYITEMTYPE_FILE_IMG,NULL,ad);
        if (ad->np->datatype == CCatAttribName::BDD_FILEMEDIA)
			m_list1.AddItem(ad->np->name,ad->GetValue(),FPSPROPERTYITEMTYPE_FILE_MEDIA,NULL,ad);
        if (ad->np->datatype == CCatAttribName::BDD_DATE)
			m_list1.AddItem(ad->np->name,ad->GetValue(),FPSPROPERTYITEMTYPE_DATE,NULL,ad);
        if (ad->np->datatype == CCatAttribName::BDD_TEXTLONG)
			m_list1.AddItem(ad->np->name,ad->GetValue(),FPSPROPERTYITEMTYPE_TEXTLONG,NULL,ad);
		page->extra_attrib_data.GetNext(pp);
		++i;
	}	
	return TRUE;  // return TRUE unless you set the focus to a control
	                // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void  CPageBDDDlgSub::OnOK() {
	int i = 0;
	POSITION pp = page->extra_attrib_data.GetHeadPosition();
	while(pp) {
		CCatAttribData* ad = page->extra_attrib_data.GetAt(pp);
		CString Name,Value;
		void* dummy;
		void* param;
		OPERATION_TYPE dummy_ot;
		m_list1.GetData(i,dummy_ot, Name, Value, dummy,param);
		ad->SetValue(Value,page);
		page->extra_attrib_data.GetNext(pp);
		++i;
	}	
}



