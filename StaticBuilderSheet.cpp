// StaticBuilderSheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "util.h"
#include "StaticBuilderSheet.h"
#include "StaticBuilder.h"
// CStaticBuilderSheet

IMPLEMENT_DYNAMIC(CStaticBuilderSheet, CPropertySheet)
CStaticBuilderSheet::CStaticBuilderSheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

CStaticBuilderSheet::CStaticBuilderSheet(LPCTSTR pszCaption, CStaticBuilder* pSB, 
										 CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	m_pStaticBuilder = pSB;
	
	if (CUtil::IsStaticBuilderMDRegistered()) AddPage(&m_page3);
	
	AddPage(&m_page0);
	AddPage(&m_page1);
	AddPage(&m_page2);
	AddPage(&m_page2b);
}

CStaticBuilderSheet::~CStaticBuilderSheet()
{
}


BEGIN_MESSAGE_MAP(CStaticBuilderSheet, CPropertySheet)
END_MESSAGE_MAP()


// CStaticBuilderSheet-Meldungshandler
#include "shop.h"
BOOL CStaticBuilderSheet::OnInitDialog()
{
	if (!CUtil::IsStaticBuilderMDRegistered()) {
		// Nicht relevant bei SB MD
		if (m_pStaticBuilder->getFolder().IsEmpty())
			m_page1.m_verzeichnis	= m_pStaticBuilder->getShop()->CatalogOnServer + "_s";
		else
			m_page1.m_verzeichnis	= m_pStaticBuilder->getFolder();
	}
	m_page0.m_url_rewrite   = m_pStaticBuilder->getUseModRewrite();
	m_page0.m_autosbuild	= m_pStaticBuilder->getAuto();
	m_page0.m_convert_not_to_lc = m_pStaticBuilder->getConvertNotToLC();
	m_page0.m_split_linklist = m_pStaticBuilder->getSplitLinkList();
	m_page0.m_split_linklist_value = m_pStaticBuilder->getSplitLinkListVal();
	m_page0.m_split_linklist_string = m_pStaticBuilder->getSplitLinkListVal_string();
	m_page0.m_linkliste		= m_pStaticBuilder->getLinkliste();

	m_page1.m_strSeparator	= m_pStaticBuilder->getSeparator();
	m_page1.m_iMaxLength	= m_pStaticBuilder->getMaxLength();
	m_page1.m_bFilename_opt = m_pStaticBuilder->getFileNameOpt();

	m_page2.m_autoindex2	= m_pStaticBuilder->getAutoindex2();
	m_page2.m_seiten_nr		= m_pStaticBuilder->getIndexSeitenNr();
	m_page2.m_index_folder	= m_pStaticBuilder->getIndexFolder();
	m_page2.m_nodetailpages = m_pStaticBuilder->getNoDetailPages();
	m_page2.m_delete_time	= m_pStaticBuilder->getDeleteTime();

	m_page2b.m_hauptka_artikel = m_pStaticBuilder->getHauptka_artikel();
	m_page2b.m_katpfad_seiten =  m_pStaticBuilder->getKatpfad_seiten();



	if (CUtil::IsStaticBuilderMDRegistered()) {
		m_page3.m_nSelectedMerch = m_pStaticBuilder->getMDSelectedMerch();
	}

	m_page2.m_bLinkStartPage2HTMLRoot = m_pStaticBuilder->getLinkStartPage2HTMLRoot();
	m_page2.m_unique_detail = m_pStaticBuilder->getUniqeDetail();

	m_page2.m_bmaxDetail = m_pStaticBuilder->getMaxDetail();

	BOOL bResult = CPropertySheet::OnInitDialog();
	
	return bResult;
}

INT_PTR CStaticBuilderSheet::DoModal()
{
	INT_PTR ret = CPropertySheet::DoModal();
	if (ret == IDOK) {
		// Seite 1
		if (!CUtil::IsStaticBuilderMDRegistered()) {
			// Nicht relevant bei SB MD
			m_pStaticBuilder->setFolder(m_page1.m_verzeichnis);
		}
		// Seite 0
		m_pStaticBuilder->setUseModRewrite(m_page0.m_url_rewrite);
		m_pStaticBuilder->setAuto(m_page0.m_autosbuild);
		m_pStaticBuilder->setConvertNotToLC(m_page0.m_convert_not_to_lc);
		m_pStaticBuilder->setSplitLinkList(m_page0.m_split_linklist);
		m_pStaticBuilder->setSplitLinkListVal(m_page0.m_split_linklist_value);
		m_pStaticBuilder->setSplitLinkListVal_string(m_page0.m_split_linklist_string);
		m_pStaticBuilder->setLinkliste(m_page0.m_linkliste);

		// Seite 1
		m_pStaticBuilder->setSeparator(m_page1.m_strSeparator);
		m_pStaticBuilder->setMaxLength(m_page1.m_iMaxLength);
		m_pStaticBuilder->setFileNameOpt(m_page1.m_bFilename_opt);

		// Seite 2
		m_pStaticBuilder->setAutoindex2(m_page2.m_autoindex2);
		m_pStaticBuilder->setIndexSeitenNr(m_page2.m_seiten_nr);
		m_pStaticBuilder->setIndexFolder(m_page2.m_index_folder);
		m_pStaticBuilder->setNoDetailPages(m_page2.m_nodetailpages);
		m_pStaticBuilder->setDeleteTime(m_page2.m_delete_time);
	
		m_pStaticBuilder->setHauptka_artikel(m_page2b.m_hauptka_artikel);
		m_pStaticBuilder->setKatpfad_seiten(m_page2b.m_katpfad_seiten);


		if (CUtil::IsStaticBuilderMDRegistered()) {
			m_pStaticBuilder->setMDSelectedMerch(m_page3.m_nSelectedMerch);
		}

		m_pStaticBuilder->setLinkStartPage2HTMLRoot(m_page2.m_bLinkStartPage2HTMLRoot);
		m_pStaticBuilder->setUniqeDetail(m_page2.m_unique_detail);
		m_pStaticBuilder->setMaxDetail(m_page2.m_bmaxDetail);


	}
	return ret;
}
