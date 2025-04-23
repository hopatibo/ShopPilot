// SeiteFormularSheet.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "SeiteFormularSheet.h"
#include "IstoolDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSeiteFormularSheet

IMPLEMENT_DYNAMIC(CSeiteFormularSheet, CPropertySheet)

CSeiteFormularSheet::CSeiteFormularSheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
	m_fpage2 = NULL;
	m_fpage3 = NULL;
	m_new_form = FALSE;
	m_fpage1 = new CSeiteFormularPg1;
	m_fpageCaptcha = new CSeiteFormularCaptcha;
	AddPage(m_fpage1);
	AddPage(m_fpageCaptcha);
}


CSeiteFormularSheet::CSeiteFormularSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
}

CSeiteFormularSheet::~CSeiteFormularSheet()
{
	delete m_fpage1;
	delete m_fpageCaptcha;
	if (m_fpage3) delete m_fpage3;
	if (m_fpage2) delete m_fpage2;
}


BEGIN_MESSAGE_MAP(CSeiteFormularSheet, CPropertySheet)
	//{{AFX_MSG_MAP(CSeiteFormularSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSeiteFormularSheet 

int CSeiteFormularSheet::DoModal() 
{
	m_fpage1->m_VorlagenVerz = m_VorlagenVerz;
	m_fpage1->page = form_page;
	m_fpage1->m_new_form = m_new_form;
	m_fpage1->m_idnr = form_page->GetIdNr();
	m_fpage1->m_name = form_page->GetTitel();
	m_fpage1->m_description = form_page->GetDescription();
	m_fpage1->m_template = form_page->GetTemplate();
	m_fpageCaptcha->m_bUseCaptcha = (positive_form ? positive_form->getUseCaptcha() : FALSE);
	
	m_fpage1->m_udc = positive_form->GetUdc(); // Ist = bei pos und neg
	int i; 
	for( i = 0;i < MAXUDC;++i) {
		if(m_pdoc->m_shop.all_udcs[i].Name == m_fpage1->m_udc)
			break;
	}
	if (i < MAXUDC) SetSheet(i); //gefunden

	int res = CPropertySheet::DoModal();
	if (res== IDOK) {
		form_page->setIdNr(m_fpage1->m_idnr);
		form_page->setDescription(m_fpage1->m_description);
		form_page->SetTitel(m_fpage1->m_name);
		form_page->setTemplate(m_fpage1->m_template);
		
		if (m_fpage2) {
			positive_form->setPageRef(form_page->GetIdNr());
			positive_form->SetMerchMailTemplate(m_fpage2->m_mailhaendler);
			positive_form->SetUsrMailTemplate(m_fpage2->m_mailkunde);
			positive_form->SetNextPage(m_fpage2->m_nextid);
			positive_form->SetMailSubject(m_fpage2->m_betreff);
			positive_form->SetNextPage(m_fpage2->m_nextid);
			positive_form->SetActionTypeNr(m_fpage2->m_actiontype_nr);
			positive_form->SetActionTemplate(m_fpage2->m_actiontempl);
			positive_form->setUseCaptcha(m_fpageCaptcha->m_bUseCaptcha);
		}
		if (m_fpage3) {
			negative_form->setPageRef(form_page->GetIdNr());
			negative_form->SetMerchMailTemplate(m_fpage3->m_mailhaendler);
			negative_form->SetUsrMailTemplate(m_fpage3->m_mailkunde);
			negative_form->SetNextPage(m_fpage3->m_nextid);
			negative_form->SetMailSubject(m_fpage3->m_betreff);
			negative_form->SetNextPage(m_fpage3->m_nextid);
			negative_form->SetActionTypeNr(m_fpage3->m_actiontype_nr);
			negative_form->SetActionTemplate(m_fpage3->m_actiontempl);
		}

		// Damit beide gleich sind und nicht 2 unterschiedliche
		// UDC-Typen gespeichert sind
		positive_form->SetUdc(m_fpage1->m_udc);
		negative_form->SetUdc(m_fpage1->m_udc);
	}
	return res;
}

BOOL CSeiteFormularSheet::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	return bResult;
}

void CSeiteFormularSheet::SetSheet(int i) {

	if (m_fpage3) { RemovePage(m_fpage3);  delete m_fpage3;}
	if (m_fpage2) { RemovePage(m_fpage2);  delete m_fpage2;}

	m_fpage2 = NULL;
	m_fpage3 = NULL;


	int s = m_pdoc->m_shop.all_udcs[i].Reactions.GetSize();
	if (s>=1) { //nur ein Formular
		m_fpage2 = new CSeiteFormularPg2(m_pdoc->m_shop.all_udcs[i].Reactions[0]->CaptionID);
		AddPage(m_fpage2);
		m_fpage2->m_VorlagenVerz = m_VorlagenVerz;
		m_fpage2->m_mailhaendler= positive_form->GetMerchMailTemplate();
		m_fpage2->m_mailkunde = positive_form->GetUsrMailTemplate();
		m_fpage2->m_nextid = positive_form->GetNextPage();
		m_fpage2->m_betreff = positive_form->GetMailSubject();
		m_fpage2->m_nextid =  positive_form->GetNextPage();
		m_fpage2->m_actiontype_nr = positive_form->GetActionTypeNr();
		m_fpage2->m_actiontempl = positive_form->GetActionTemplate();
	}
	if (s>=2) { // zwei Formulare
		m_fpage3 = new CSeiteFormularPg3(m_pdoc->m_shop.all_udcs[i].Reactions[1]->CaptionID);
		AddPage(m_fpage3);
		m_fpage3->m_VorlagenVerz = m_VorlagenVerz;
		m_fpage3->m_mailhaendler= negative_form->GetMerchMailTemplate();
		m_fpage3->m_mailkunde = negative_form->GetUsrMailTemplate();
		m_fpage3->m_nextid = negative_form->GetNextPage();
		m_fpage3->m_betreff = negative_form->GetMailSubject();
		m_fpage3->m_nextid =  negative_form->GetNextPage();
		m_fpage3->m_actiontype_nr = negative_form->GetActionTypeNr();
		m_fpage3->m_actiontempl = negative_form->GetActionTemplate();
	}
};


