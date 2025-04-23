#include "stdafx.h"
#include "ItemGSPage6.h"

#include "FileDialogs.h"
#include "Istool.h"
#include "ItemSheet.h"
#include "catobj.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include <process.h>

#include "CatAttrib.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CItemGSPage6, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemGSPage6
CItemGSPage6::CItemGSPage6() : CPropertyPageExt(CItemGSPage6::IDD)
{
	//{{AFX_DATA_INIT(CItemGSPage6)
	//}}AFX_DATA_INIT
	m_pBuffer = NULL;
	m_list1.SetModifiedFlag(&m_bLoaded);
}

CItemGSPage6::~CItemGSPage6()
{
}


void CItemGSPage6::BuildBufferFromCtrl()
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


BOOL CItemGSPage6::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_list1.m_VorlagenVerz = m_VorlagenVerz;
	m_list1.Initial("Name", 80, "Wert", 280);
	return TRUE;  // return TRUE unless you set the focus to a control
	                // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CItemGSPage6::EnableDialog(BOOL show) {
	m_list1.DeleteAllItems();
//	SetInitialBuffer();

	int i = 0;
	CNVBuffer *p;
	p = m_pBuffer;
	while(p) {
        if (p->ad->np->datatype == CCatAttribName::BDD_TEXTNUM)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_TEXT,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEHTML)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_FILE_HTML,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEIMG)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_FILE_IMG,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEMEDIA)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_FILE_MEDIA,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_DATE)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_DATE,NULL,p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_TEXTLONG)
			m_list1.AddItem(p->ad->np->name,p->value,FPSPROPERTYITEMTYPE_TEXTLONG,NULL,p->ad);
		p = p->next;
		++i;
	}	

	if (!show) {
		m_list1.EnableWindow(false);
	} else {
		m_list1.EnableWindow(true);
	}
}

void CItemGSPage6::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemGSPage6)
	DDX_Control(pDX, IDC_LIST1, m_list1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CItemGSPage6, CPropertyPage)
	//{{AFX_MSG_MAP(CItemGSPage6)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/*
void CItemGSPage6::OnOK() 
{
	if (!m_ps->GetItem()->extra_attrib_data.IsEmpty()) {
		POSITION p = m_ps->GetItem()->extra_attrib_data.GetHeadPosition();
		while(p) { // für alle Data Einträge
			int dummy_index;
			OPERATION_TYPE dummy_op_type;
			void *dummy_ptr;
			CString data;

			CCatAttribData *ad = m_ps->GetItem()->extra_attrib_data.GetAt(p);
			m_list1.FindData(ad->np->name,dummy_index,dummy_op_type,data,dummy_ptr,dummy_ptr);
			ad->SetValue(data,m_ps->GetItem());
			m_ps->GetItem()->extra_attrib_data.GetNext(p);
		}
	}
	SetModified(false);
}
*/

BOOL CItemGSPage6::OnKillActive() 
{
	if (m_ps->GetActivePage() == this) {
			BuildBufferFromCtrl();
	}
	return CPropertyPage::OnKillActive();
}


BOOL CItemGSPage6::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();

	if (m_ps->GetItem())
		EnableDialog(!m_ps->GetItem()->GetLink());
	else 
		EnableDialog(FALSE);
	return status;
}

/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemGSPage6::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_LIST1);
	ASSERT(d1);
	
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 20, pr.bottom);
	d1->MoveWindow(&pr);
}


// Buffer ins Item schreiben
void CItemGSPage6::SaveData()
{	
	CNVBuffer *p;

	if (m_ps->GetActivePage() == this) {
			BuildBufferFromCtrl();
	}

	p= m_pBuffer;

	if (!item->extra_attrib_data.IsEmpty()) {
		POSITION pos = item->extra_attrib_data.GetHeadPosition();
		while(pos && p) { // für alle Data Einträge
			CCatAttribData *ad = item->extra_attrib_data.GetAt(pos);
			ad->SetValue(p->value,item);
			p = p->next;
			item->extra_attrib_data.GetNext(pos);
		}
	}
}



void CItemGSPage6::SetInitialBuffer()
{
	CNVBuffer::DeleteBuffer(&m_pBuffer);
	CNVBuffer *p, *np;

	// Wenn CItem == NULL dann liegt keine gültige Selektion vor.
	if (!m_ps->GetItem()) return;
	if (!item) return;

	m_bLoaded = TRUE; //artikel geladen

	POSITION pos = LINK(item)->extra_attrib_data.GetHeadPosition();
	while(pos) { // für alle Data Einträge
		CCatAttribData * ad = LINK(item)->extra_attrib_data.GetAt(pos);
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
		LINK(item)->extra_attrib_data.GetNext(pos);
	}
}

BOOL CItemGSPage6::IsModified() 
{
	if (m_bLoaded) { //nur wenn Artikel geladen
		if (m_ps->GetActivePage() == this) {
			BuildBufferFromCtrl();
		}
		if (m_pBuffer) { // Buffer schon angelegt
			if (CNVBuffer::AreListsEuqal(&(item->extra_attrib_data),m_pBuffer))
				return FALSE;
			return TRUE;
		}
	} 
	return FALSE;
}
