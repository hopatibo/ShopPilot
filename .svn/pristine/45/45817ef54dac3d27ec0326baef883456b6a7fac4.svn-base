// StyleTempl.cpp: Implementierung der Klasse CStyleTempl.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "istool.h"
#include "shop.h"
#include "istooldoc.h"
#include <direct.h>
#include <stdlib.h>
#include <stdio.h>
#include "StyleTempl.h"
#include "util.h"
#include "sqltodataobj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CStyleTempl* CStyleTempl::root = NULL; //root

CString CStyleTempl::m_VorlagenVerz;

void CStyleTempl::Init( CString VorlagenVerz) {

	m_VorlagenVerz = VorlagenVerz;
	CStyleTempl *last;
	while (root) {  // alte löschen
		last = root;
		root = root->next;
		delete last; 
	}
	new CStyleTempl("advanced");
	new CStyleTempl("simple");
	new CStyleTempl("noFrames"); //StyleTemplate für "keineFrames"
	new CStyleTempl("shop4");    //StyleTemplate für "keineFrames"
}

CStyleTempl* CStyleTempl::Find(CString xName ) {
	CStyleTempl* sp = root;
	while (sp) {
		if (sp->Name == xName) 
			return sp;
		sp=sp->next;
	}
	return NULL; //darf eigentlich nicht vorkommen
}

CStyleTempl::CStyleTempl(CString xName)
{

	// am Anfang einketten
	if (root) {
		root->prev =this;
	}
	next = root;
	prev = NULL;
	root = this;

	if (xName == "advanced") {
		Name = xName;
		VerzTempl   = "adv_verz.html";
		ProduTempl  = "adv_produkt.html";
		DetailTempl = "adv_detail.html";

		CartTempl	= "adv_cart.html";
		Cart2Templ	= "adv_cart2.html";
		NaviTempl   = "adv_navi.html";
		OrderTempl  = "adv_order.html";
		SearchTempl = "adv_suchergebnis.html";
		NotFoundTempl="adv_notfound.html";

		LoginEingTempl ="adv_login_eing.html";
		LoginOkTempl   ="adv_login_ok.html";
		LoginErrTempl  ="adv_login_err.html";

		ErrTempl	   ="adv_err.html";
		OrderListTempl ="adv_orderlist.html";
		BestellhinwTempl="adv_bestellhinw.html";
		MailMTempl ="adv_mail.txt";
		MailCTempl ="adv_mail.txt";

		RegisterAddFile("iboislog1.gif");
		RegisterAddFile("iboislog1s.gif");

		dataBase = "liveview.mdb";
	}
	else if (xName == "simple") 	{
		Name = xName;
		VerzTempl   = "sip_verz.html";
		ProduTempl  = "sip_produkt.html";
		DetailTempl = "sip_detail.html";

		CartTempl   = "sip_cart.html";
		Cart2Templ  = "sip_cart2.html";
		NaviTempl   = "sip_navi.html";
		OrderTempl  = "sip_order.html";
		SearchTempl = "sip_suchergebnis.html";
		NotFoundTempl="sip_notfound.html";

		LoginEingTempl ="sip_login_eing.html";
		LoginOkTempl   ="sip_login_ok.html";
		LoginErrTempl  ="sip_login_err.html";

		ErrTempl	   ="sip_err.html";
		OrderListTempl ="sip_orderlist.html";
		BestellhinwTempl="sip_bestellhinw.html";

		MailMTempl ="sip_mail.txt";
		MailCTempl ="sip_mail.txt";

		dataBase = "liveview.mdb";
	}
	else if (xName == "noFrames"){ //Keine Frames, Dateien beginnen mit p_
		Name = xName;
		VerzTempl   = "p_verz.html";
		ProduTempl  = "p_produkt.html";
		DetailTempl = "p_detail.html";

		CartTempl	= "p_cart.html";
		Cart2Templ	= "p_cart2.html";
		NaviTempl   = "p_navi.html";
		OrderTempl  = "p_order.html";
		SearchTempl = "p_suchergebnis.html";
		NotFoundTempl="p_notfound.html";

		LoginEingTempl ="p_login_eing.html";
		LoginOkTempl   ="p_login_ok.html";
		LoginErrTempl  ="p_login_err.html";

		ErrTempl	   ="p_err.html";
		OrderListTempl ="p_orderlist.html";
		BestellhinwTempl="p_bestellhinw.html";

		MailMTempl ="adv_mail.txt";
		MailCTempl ="adv_mail.txt";

		RegisterAddFile("iboislog1.gif");
		RegisterAddFile("iboislog1s.gif");

		RegisterAddFile("p_impressum.html");
		RegisterAddFile("p_agb.html");

		dataBase = "liveview.mdb";
	}
	else if (xName == "shop4"){ //Keine Frames, Dateien beginnen mit p_
		Name = xName;
		// Ordenr anlegen
		_mkdir(m_VorlagenVerz + "\\html_de");
		_mkdir(m_VorlagenVerz + "\\files_de");
		_mkdir(m_VorlagenVerz + "\\mail");
		_mkdir(m_VorlagenVerz + "\\css");
		_mkdir(m_VorlagenVerz + "\\scripts");
		_mkdir(m_VorlagenVerz + "\\scripts\\IBOFormBuilder");
		_mkdir(m_VorlagenVerz + "\\images");
		_mkdir(m_VorlagenVerz + "\\images\\other");
		_mkdir(m_VorlagenVerz + "\\images\\product");
		_mkdir(m_VorlagenVerz + "\\images\\category");
		_mkdir(m_VorlagenVerz + "\\embedded");
		_mkdir(m_VorlagenVerz + "\\files_de");
		_mkdir(m_VorlagenVerz + "\\css");
		_mkdir(m_VorlagenVerz + "\\css\\mixins");
		_mkdir(m_VorlagenVerz + "\\pnotes");

		inc_doctype = "html_de/inc_doctype.html";
		inc_head = "html_de/inc_head.html";
		inc_body_header = "html_de/inc_body_header.html";
		inc_body_footer = "html_de/inc_body_footer.html";
		inc_body_left	= "html_de/inc_body_left.html";
		inc_body_right  = "html_de/inc_body_right.html";

		VerzTempl   = "html_de/p_verz.html";
		ProduTempl  = "html_de/p_prod.html";
		DetailTempl = "html_de/p_detail.html";

		CartTempl	= "html_de/p_cart.html";
		Cart2Templ	= "html_de/p_cart.html";
		OrderTempl  = "html_de/p_order.html";
		SearchTempl = "html_de/p_suchergebnis.html";
		NotFoundTempl="html_de/p_notfound.html";

		LoginEingTempl ="html_de/p_login_eing.html";
		LoginOkTempl   ="html_de/p_login_ok.html";
		LoginErrTempl  ="html_de/p_login_err.html";

		ErrTempl	   ="html_de/p_meldung.html";
		OrderListTempl ="html_de/p_orderlist.html";
		BestellhinwTempl="html_de/p_bestellhinw.html";


		MailMTempl ="mail/mail_bestellung_haendler.html";
		MailCTempl ="mail/mail_bestellung_kunde.html";

		RegisterAddFile("html_de/p_altorder_auswahl.html");
		RegisterAddFile("html_de/p_altorder_bestellformular.html");
		RegisterAddFile("html_de/p_altorder_zusammenfassung.html");
		RegisterAddFile("html_de/p_altorder_zahlungsart.html");
		RegisterAddFile("html_de/p_altorder_zahlungsart_lastschrift.html");

		RegisterAddFile("html_de/p_fav.html");
		RegisterAddFile("html_de/p_fav_empty.html");

		RegisterAddFile("html_de/p_impressum.html");
		RegisterAddFile("html_de/p_agb.html");
		RegisterAddFile("html_de/p_versandkosten.html");
		RegisterAddFile("html_de/p_datenschutz.html");

		RegisterAddFile("html_de/p_bestellung_ok.html");
		RegisterAddFile("files_de/disclaimer.html",true);
		RegisterAddFile("files_de/agb.html",true);
		RegisterAddFile("files_de/footer.html",true);
		RegisterAddFile("files_de/footer_mails.html",true);
		RegisterAddFile("files_de/impressum.html",true);
		RegisterAddFile("files_de/shipping.html",true);
		RegisterAddFile("files_de/datenschutz.html",true);

		RegisterAddFile("images/other/company-logo.jpg",true);
		RegisterAddFile("images/other/loading.gif",true);
		RegisterAddFile("images/other/availability_high.png",true);
		RegisterAddFile("images/other/availability_low.png",true);
		RegisterAddFile("images/other/availability_medium.png",true);

		RegisterAddFile("scripts/user.ipl",true);
		RegisterAddFile("scripts/template_mails.ipl",true);
		RegisterAddFile("scripts/template.ipl",true);
		RegisterAddFile("scripts/socialbookmarks.ipl",true);
		RegisterAddFile("scripts/seo_data.ipl",true);
		RegisterAddFile("scripts/seo.ipl",true);
		RegisterAddFile("scripts/preis.ipl",true);
		RegisterAddFile("scripts/orderprocess.ipl",true);
		RegisterAddFile("scripts/menue.ipl",true);
		RegisterAddFile("scripts/location.ipl",true);
		RegisterAddFile("scripts/lastviewed.ipl",true);
		RegisterAddFile("scripts/item.ipl",true);
		RegisterAddFile("scripts/header_categories.ipl",true);
//		RegisterAddFile("scripts/grunt.ipl");
		RegisterAddFile("scripts/globals.ipl",true);
		RegisterAddFile("scripts/carousel.ipl",true);
		RegisterAddFile("scripts/sass.ipl",true);

		RegisterAddFile("scripts/blueimp_gallery.ipl",true);
//      Muss nach Modul Installation kopiert werden
//		RegisterAddFile("scripts/IBOFormBuilder/IBOFormBuilder_defs.pm");

		RegisterAddFile("stdall.ipl",true);
		RegisterAddFile("stdcart.ipl",true);
		RegisterAddFile("stdplacecart.ipl",true);
//		RegisterAddFile("mytexts.pm");


		RegisterAddFile("embedded/cart.html",true);
		RegisterAddFile("embedded/cart.ipl",true);
		RegisterAddFile("embedded/cross.ipl",true);
		RegisterAddFile("embedded/cross.txt",true);
		RegisterAddFile("embedded/lastviewed.ipl",true);
		RegisterAddFile("embedded/lastviewed.txt",true);
		RegisterAddFile("embedded/minicart.ipl",true);
		RegisterAddFile("embedded/minicart.txt",true);
		RegisterAddFile("embedded/topsellers.html",true);

		RegisterAddFile("css/stile.css",true);
		RegisterAddFile("css/stile.scss");
		RegisterAddFile("css/_variables.scss");
		RegisterAddFile("css/README.scss");
		RegisterAddFile("css/mixins/_other.scss");

		RegisterAddFile("pnotes/index.html");

		RegisterAddFile("images/product/artnr1_1.jpg");
		RegisterAddFile("images/product/artnr1_2.jpg");
		RegisterAddFile("images/product/artnr1_3.jpg");
		RegisterAddFile("images/product/artnr1_4.jpg");
		RegisterAddFile("images/product/artnr2_1.jpg");
		RegisterAddFile("images/product/artnr2_2.jpg");
		RegisterAddFile("images/product/artnr2_3.jpg");
		RegisterAddFile("images/product/artnr2_4.jpg");
		RegisterAddFile("images/product/artnr3_1.jpg");
		RegisterAddFile("images/product/artnr3_2.jpg");
		RegisterAddFile("images/product/artnr3_3.jpg");
		RegisterAddFile("images/product/artnr3_4.jpg");

		RegisterAddFile("images/category/bauhelm.jpg");
		RegisterAddFile("images/category/berufsbekleidung.jpg");
		RegisterAddFile("images/category/handschuhe.jpg");

		RegisterAddFile("html_de/p_registrieren.html");
		RegisterAddFile("html_de/p_registrieren_ok.html");

		RegisterAddFile("html_de/p_passwortvergessen.html");
		RegisterAddFile("mail/mail_passwortvergessen.html");
		RegisterAddFile("html_de/p_passwortvergessen_ok.html");
		RegisterAddFile("html_de/p_passwortvergessen_err.html");

		RegisterAddFile("html_de/p_kontakt.html");
		RegisterAddFile("html_de/p_feedback_ok.html");
		RegisterAddFile("mail/mail_feedback_kunde.html");
		RegisterAddFile("mail/mail_feedback_haendler.html");
		


		modules_needed.AddHead("ajax");
		modules_needed.AddHead("ajaxlib");
		modules_needed.AddHead("iboformbuilder");
		modules_needed.AddHead("kundenkonto2");
		modules_needed.AddHead("shoppilot-jquery");
		modules_needed.AddHead("shoppilot-bootstrap");

		dataBase = "liveview.mdb";
	}
	RegisterFiles();
}


CStyleTempl::~CStyleTempl()
{
	if (prev) {
		prev->next = next;
	} else 
		root = next; 
	if (next) {
		next->prev = prev;
	}
}

void CStyleTempl::RegisterAddFile(CString file,boolean ext)
{
	AllFiles.AddTail(file);
	if (ext) {
		ExtFiles.AddTail(file);
	}
}

void CStyleTempl::RegisterFiles()
{
	
		AllFiles.AddTail(inc_doctype);
		ExtFiles.AddTail(inc_doctype);
		AllFiles.AddTail(inc_head);
		ExtFiles.AddTail(inc_head);
		AllFiles.AddTail(inc_body_header);
		ExtFiles.AddTail(inc_body_header);
		AllFiles.AddTail(inc_body_footer);
		ExtFiles.AddTail(inc_body_footer);
		AllFiles.AddTail(inc_body_left);
		ExtFiles.AddTail(inc_body_left);
		AllFiles.AddTail(inc_body_right);
		ExtFiles.AddTail(inc_body_right);

		AllFiles.AddTail(CartTempl);
		/* Wird sonst 2x kopiert und führt zu Nachfrage ob überschrieben werden soll */
		if (Cart2Templ != CartTempl) AllFiles.AddTail(Cart2Templ);
		AllFiles.AddTail(DetailTempl);
		AllFiles.AddTail(MailCTempl);
		/* Wird sonst 2x kopiert und führt zu Nachfrage ob überschrieben werden soll */
		if (MailCTempl != MailMTempl) AllFiles.AddTail(MailMTempl);
		AllFiles.AddTail(NaviTempl);
		AllFiles.AddTail(OrderTempl);
		AllFiles.AddTail(ProduTempl);
		AllFiles.AddTail(SearchTempl);
		AllFiles.AddTail(NotFoundTempl);
		AllFiles.AddTail(VerzTempl);
		AllFiles.AddTail(LoginEingTempl);
		AllFiles.AddTail(LoginOkTempl);
		AllFiles.AddTail(LoginErrTempl);
		AllFiles.AddTail(ErrTempl);		// cru: neu Meldungsseiten
		AllFiles.AddTail(dataBase);    // *.mdb-Datei kopieren (für Liveview)

// Zeilen aus der Liste abarbeiten
	POSITION opos = ExtFiles.GetHeadPosition();
	while (opos)
	{
		CString file = ExtFiles.GetAt(opos);

		{
			CStringList err;
			SQLtoDataObj* sdo = new SQLtoDataObj(pISTOOLDOC, &err, SQLtoDataObj::CalledBy::modulinstallation);		
			CString line = "INSERT INTO EXTFILES (FILE) VALUES ('"+file+"')";
			CString quotedline = line;
			quotedline.Replace(",","\\,");
			sdo->Create("Q,0," + quotedline); 

			delete sdo;
		}
		ExtFiles.GetNext(opos);
	}
	

}

#include "FileOverwriteBox.h"
void CStyleTempl::CopyFiles(CString srcdir, CString destdir, int css)
{
	int overwritemode = -1;
	POSITION p = AllFiles.GetHeadPosition();
	CString s;
	while (p) { 
		s = AllFiles.GetAt(p);
		if (s.GetLength() > 3) { 
			BOOL bCopy = TRUE;
			CFileFind fftemp;
			CString destfile = destdir +"\\"+ s;
			if (fftemp.FindFile(destfile)) 
			{
				bCopy = FALSE;
				if (!((overwritemode == OVERWRITE_ALL) || (overwritemode == OVERWRITE_NONE)))
				{
					CFileOverwriteBox box("Datei überschreiben?", "Datei überschreiben?", destfile, &overwritemode);
					int i = box.DoModal();
				}
				if ((overwritemode == OVERWRITE_ALL) || (overwritemode == OVERWRITE_YES)) 
					bCopy = TRUE;
				else
					bCopy = FALSE;
			}	

			if (bCopy) {
 				if(!CopyFile(srcdir +"\\"+ s,destdir +"\\"+ s,FALSE))
					AfxMessageBox("Datei kann nicht kopiert werden:\n" +
					srcdir +"\\"+ s,
					MB_ICONEXCLAMATION);
			}
		}
		AllFiles.GetNext(p);
	}
}

void CStyleTempl::UnRegisterAll()
{
	AllFiles.RemoveAll();
}
