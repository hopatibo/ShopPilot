// OrderPageBD.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderPageBD.h"
#include "OrderSheet.h"
#include "istooldoc.h"
#include "statobj.h"
#include "catattrib.h"


// COrderPageBD-Dialogfeld

IMPLEMENT_DYNAMIC(COrderPageBD, CPropertyPage)
COrderPageBD::COrderPageBD()
	: CPropertyPageExt(COrderPageBD::IDD)
{
	m_pBuffer = NULL;
	m_list1.SetModifiedFlag(&m_bLoaded);
}

COrderPageBD::~COrderPageBD()
{
}

void COrderPageBD::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_list1);
}


BEGIN_MESSAGE_MAP(COrderPageBD, CPropertyPage)
END_MESSAGE_MAP()


// COrderPageBD-Meldungshandler
BOOL COrderPageBD::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	m_list1.Initial("Name", 80, "Wert", 280);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void COrderPageBD::SaveData()
{
	CNVBuffer *p;

	if (m_ps->GetActivePage() == this) {
			BuildBufferFromCtrl();
	}

	p= m_pBuffer;

	if (!order->extra_attrib_data.IsEmpty()) {
		POSITION pos = order->extra_attrib_data.GetHeadPosition();
		while(pos && p) { // für alle Data Einträge
			CCatAttribData *ad = order->extra_attrib_data.GetAt(pos);
			ad->SetValue(p->value,order);
			p = p->next;
			order->extra_attrib_data.GetNext(pos);
		}
	}
}

void COrderPageBD::BuildBufferFromCtrl()
{
	CNVBuffer::DeleteBuffer(&m_pBuffer);
	for (int i = 0; i < m_list1.GetItemCount(); i++) {
		CString Name,Value;
		void* dummy;
		void* param;
		OPERATION_TYPE dummy_ot;
		m_list1.GetData(i,dummy_ot, Name, Value, dummy,param);
		CNVBuffer::AddBuffer(&m_pBuffer,Value,(CCatAttribData*) param);	
	}

}


void COrderPageBD::SetInitialBuffer()
{
	CNVBuffer::DeleteBuffer(&m_pBuffer);
	CNVBuffer *p, *np;

	if (!order) return;

	POSITION pos = order->extra_attrib_data.GetHeadPosition();
	while(pos) { // für alle Data Einträge
		CCatAttribData * ad = order->extra_attrib_data.GetAt(pos);
		np = new CNVBuffer;
		if (m_pBuffer) {
			p->next = np;
			p = np;
		} else { // erstes Element
			(m_pBuffer) = np;
			p = np;
		}
		p->value = ad->GetValue();
		p->ad = ad;
		order->extra_attrib_data.GetNext(pos);
	}
}

BOOL COrderPageBD::IsModified() 
{
	if (m_bLoaded) { //nur wenn Artikel geladen
		if (m_ps->GetActivePage() == this) {
			BuildBufferFromCtrl();
		}
		if (CNVBuffer::AreListsEuqal(&(order->extra_attrib_data),m_pBuffer))
			return FALSE;
		return TRUE;
	}
	return FALSE;
}

BOOL COrderPageBD::OnKillActive() 
{
	BuildBufferFromCtrl();
	return CPropertyPageExt::OnKillActive();
}

void COrderPageBD::EnableDialog(BOOL show) {
	m_list1.DeleteAllItems();
	SetInitialBuffer();

	int i = 0;
	CNVBuffer *p;
	p = m_pBuffer;
	while(p) {
        if (p->ad->np->datatype == CCatAttribName::BDD_TEXTNUM)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_TEXT);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEHTML)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_FILE_HTML);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEIMG)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_FILE_IMG);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEMEDIA)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_FILE_MEDIA);
        if (p->ad->np->datatype == CCatAttribName::BDD_DATE)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_DATE);
        if (p->ad->np->datatype == CCatAttribName::BDD_TEXTLONG)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_TEXTLONG);
		p = p->next;
		++i;
	}	

	if (!show) {
		m_list1.EnableWindow(false);
	} else {
		m_list1.EnableWindow(true);
	}
}

void COrderPageBD::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_LIST1);
	ASSERT(d1);
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);

	CRect wr;
	GetWindowRect(&wr);
	ScreenToClient(&wr);
	
	pr = CRect(pr.left, pr.top, width - 20, wr.Height() - 10);
	d1->MoveWindow(&pr);
}


BOOL COrderPageBD::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	
	if (m_ps->m_pOrder)
		EnableDialog(TRUE);
	else 
		EnableDialog(FALSE);	

	return status;
}