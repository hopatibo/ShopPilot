// HaendlerBenutzerdefPg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "HaendlerBenutzerdefPg.h"

#include "FileDialogs.h"
#include "HaendlerProp.h"
#include "catobj.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include <process.h>

#include "CatAttrib.h"


// CHaendlerBenutzerdefPg-Dialogfeld

IMPLEMENT_DYNCREATE(CHaendlerBenutzerdefPg, CPropertyPage)
CHaendlerBenutzerdefPg::CHaendlerBenutzerdefPg()
	: CPropertyPageExt(CHaendlerBenutzerdefPg::IDD)
{
	m_pBuffer = NULL;
	m_list1.SetModifiedFlag(&m_bLoaded);
}

CHaendlerBenutzerdefPg::~CHaendlerBenutzerdefPg()
{
}

void CHaendlerBenutzerdefPg::BuildBufferFromCtrl()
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

BOOL CHaendlerBenutzerdefPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_list1.m_VorlagenVerz = m_VorlagenVerz;
	m_list1.Initial("Name", 80, "Wert", 280);
	return TRUE;  // return TRUE unless you set the focus to a control
	                // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CHaendlerBenutzerdefPg::EnableDialog(BOOL show) {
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

void CHaendlerBenutzerdefPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPageExt::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_list1);
}


BEGIN_MESSAGE_MAP(CHaendlerBenutzerdefPg, CPropertyPageExt)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

BOOL CHaendlerBenutzerdefPg::OnKillActive() 
{
	return CPropertyPage::OnKillActive();
}

BOOL CHaendlerBenutzerdefPg::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();

	if (m_ps->m_pHaendler)
		EnableDialog(TRUE);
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
void CHaendlerBenutzerdefPg::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_LIST1);
	ASSERT(d1);
	
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 20, pr.top + height - 20);
	d1->MoveWindow(&pr);
}

// Buffer ins Item schreiben
void CHaendlerBenutzerdefPg::SaveData()
{	
	CNVBuffer *p;

	if (m_ps->GetActivePage() == this) {
			BuildBufferFromCtrl();
	}

	p= m_pBuffer;

	if (!haendler->extra_attrib_data.IsEmpty()) {
		POSITION pos = haendler->extra_attrib_data.GetHeadPosition();
		while(pos && p) { // für alle Data Einträge
			CCatAttribData *ad = haendler->extra_attrib_data.GetAt(pos);
			CString val = p->value;
			if (ad->name == "XSTATICDIR") {
				if (val.GetLength()) {
					if (val[0] == '/') val.Delete(0,1);
				}
				if (val.GetLength()) {
					if (val[val.GetLength()-1] == '/') val.Delete(val.GetLength()-1, 1);
				}
				if (val != p->value) {
					// Speichern und Darstellung neu aufbauen
					p->value = val;
					EnableDialog(m_list1.IsWindowVisible());
				}
			}
			ad->SetValue(p->value,haendler);
			p = p->next;
			haendler->extra_attrib_data.GetNext(pos);
		}
	}
}



void CHaendlerBenutzerdefPg::SetInitialBuffer()
{
	CNVBuffer::DeleteBuffer(&m_pBuffer);
	CNVBuffer *p, *np;

	// Wenn CItem == NULL dann liegt keine gültige Selektion vor.
	if (!m_ps->m_pHaendler) return;
	if (!haendler) return;

	m_bLoaded = TRUE; //artikel geladen

	POSITION pos = haendler->extra_attrib_data.GetHeadPosition();
	while(pos) { // für alle Data Einträge
		CCatAttribData * ad = haendler->extra_attrib_data.GetAt(pos);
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
		haendler->extra_attrib_data.GetNext(pos);
	}
}

BOOL CHaendlerBenutzerdefPg::IsModified() 
{
	if (m_bLoaded) { //nur wenn Artikel geladen
		if (m_ps->GetActivePage() == this) {
			BuildBufferFromCtrl();
		}
		if (CNVBuffer::AreListsEuqal(&(haendler->extra_attrib_data),m_pBuffer))
			return FALSE;
		return TRUE;
	} 
	return FALSE;
}
