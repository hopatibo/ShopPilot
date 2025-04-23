// ShopWizzard.cpp: Implementierung der Klasse ShopWizzard.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "ShopWizzard.h"
#include "IstoolDoc.h"
#include "PageDlg.h"
#include "Util.h"
#include "ImportDlg.h"
#include "MyPropertySheet.h"
#include "MyPropertyPage1.h"
#include "pilotini.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

ShopWizzard::ShopWizzard(CIstoolDoc *doc)
{
	pd = doc;

}

ShopWizzard::~ShopWizzard()
{
}

BOOL ShopWizzard::NewShop()
{
	ps = new CNewShop(this);

	ps->m_pPage2->m_startseite = "index.html";
	ps->m_pPage2->m_webserver ="http://demo.shoppilot.de";
	ps->m_pPage2->m_server_katalogverz="mein-shop";
	ps->m_pPage2->m_serverkatalogverz_asym="";
	ps->m_pPage2->m_server_cgibin ="cgi-bin";
	ps->m_pPage2->m_server_cgibin_alias ="";

	ps->m_pPage3->m_webserver ="http://127.0.0.1:8085";
	ps->m_pPage3->m_server_cgibin ="cgi-bin";
	ps->m_pPage3->m_server_cgibin_alias ="";
	ps->m_pPage3b->m_secure_webserver ="https://demo.shoppilot.de"; 
	ps->m_pPage3b->m_crypt_on = 0;
    ps->m_pPage3b->m_bMD5PWDOnline = 0;




	if (ps->DoModal() != ID_WIZFINISH) return FALSE;

	pd->m_shop.ShopLayout = (CShop::Layouts) ps->m_pPage1->selected_layout;
	pd->m_shop.m_Catalog = ps->m_pPage1->m_VorlagenVerz;

	pd->m_shop.m_SelStyleName = ps->m_pPage1->SelectedStyle->Name;

	pd->m_shop.IndexName.SetFilename(ps->m_pPage2->m_startseite);
	pd->m_shop.WebServer = ps->m_pPage2->m_webserver;
	pd->m_shop.CatalogOnServer = ps->m_pPage2->m_server_katalogverz;
	pd->m_shop.CatalogOnServerAsym = ps->m_pPage2->m_serverkatalogverz_asym;
	pd->m_shop.CgiOnServer = ps->m_pPage2->m_server_cgibin;
	pd->m_shop.CgiOnSrvAlias= ps->m_pPage2->m_server_cgibin_alias;

	pd->m_shop.LocWebServer = ps->m_pPage3->m_webserver;
	pd->m_shop.LocCgiOnServer = ps->m_pPage3->m_server_cgibin;
	pd->m_shop.LocCgiOnSrvAlias = ps->m_pPage3->m_server_cgibin_alias;

	pd->m_shop.SecureWebServer = ps->m_pPage3b->m_secure_webserver;
	pd->m_shop.crypt_on = ps->m_pPage3b->m_crypt_on;
	pd->m_shop.m_bMD5PWDOnline = ps->m_pPage3b->m_bMD5PWDOnline;

	if (ps->m_pPage1->SelectedStyle) { //Template des gewählten Style
		//default Templates für Verzeichnis und Produktseiten eintragen
		pd->m_shop.def_templ_verz = ps->m_pPage1->SelectedStyle->VerzTempl;
		pd->m_shop.def_templ_produ = ps->m_pPage1->SelectedStyle->ProduTempl ;
		CPage::def_temp_verz = ps->m_pPage1->SelectedStyle->VerzTempl;
		CPage::def_temp_produ = ps->m_pPage1->SelectedStyle->ProduTempl ;	
	}
	
	// index2 wird nicht benötigt
	if (pd->m_shop.ShopLayout == CShop::LO_BOTH)  	pd->m_shop.index2.enabled = FALSE;

	// Frames anlegen
	if ((pd->m_shop.ShopLayout == CShop::LO_LEFT) || 
	   (pd->m_shop.ShopLayout == CShop::LO_NONE)){
		CFrame*	f = new CFrame();
		f->SetType(CFrame::FT_NAVI);
		if (ps->m_pPage1->SelectedStyle) { //Template des gewählten Style
				f->SetTemplate(ps->m_pPage1->SelectedStyle->NaviTempl);

		}
		pd->myframes.AddTail(f);
	}
    CFrame*	f = new CFrame();
	f->SetType(CFrame::FT_ORDER);
	if (ps->m_pPage1->SelectedStyle) { //Template des gewählten Style
				f->SetTemplate(ps->m_pPage1->SelectedStyle->OrderTempl);
				f->SetTemplMerchAck(ps->m_pPage1->SelectedStyle->MailMTempl);
				f->SetTemplCustAck(ps->m_pPage1->SelectedStyle->MailCTempl);
	}
    pd->myframes.AddTail(f);

	f = new CFrame();
	f->SetType(CFrame::FT_CART);
	if (ps->m_pPage1->SelectedStyle) { //Template des gewählten Style
				f->SetTemplate(ps->m_pPage1->SelectedStyle->CartTempl);
				f->SetAltCartTempl(ps->m_pPage1->SelectedStyle->Cart2Templ);
	}
    pd->myframes.AddTail(f);

	f = new CFrame();
	f->SetType(CFrame::FT_SEARCH);
	if (ps->m_pPage1->SelectedStyle) { //Template des gewählten Style
				f->SetTemplate(ps->m_pPage1->SelectedStyle->SearchTempl);
				f->SetTemplCustAck(ps->m_pPage1->SelectedStyle->NotFoundTempl);
	}
    pd->myframes.AddTail(f);


	f = new CFrame();
	f->SetType(CFrame::FT_MESSAGE);
	if (ps->m_pPage1->SelectedStyle) { //Template des gewählten Style
//				f->SetTemplate(ps->m_pPage1->SelectedStyle->MessageOrderTempl);
//				f->SetTemplCustAck(ps->m_pPage1->SelectedStyle->MessageErrTempl);
	}
    pd->myframes.AddTail(f);

	f = new CFrame();
	f->SetType(CFrame::FT_HAENDLER);
	if (ps->m_pPage1->SelectedStyle) { //Template des gewählten Style
//				f->SetTemplate(ps->m_pPage1->SelectedStyle->MessageOrderTempl);
//				f->SetTemplCustAck(ps->m_pPage1->SelectedStyle->MessageErrTempl);
	}
    pd->myframes.AddTail(f);

	pd->m_shop.LicenseKey = "c46a-0fda-db70-398d-3166-314b-3539"; //demo.shoppilot.de
	CUtil::m_isdecode = FALSE; // noch nicht decodiert

	// zunächst lokal erzeugen
	pd->m_shop.m_destin = 0;

	

	return TRUE;
}

void ShopWizzard::OnWizard()
{
//	CNewShop ps;
//	ps->DoModal();
}

