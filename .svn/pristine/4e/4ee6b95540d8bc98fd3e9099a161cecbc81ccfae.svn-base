#pragma once
#include "afx.h"

#include "utilimage.h"

const CString AUTOSCALE_OUTDIR = "generatedimgs";

class CSubItem;

class CAutoGenImage :
	public CObject
{
public:
	CAutoGenImage();
	CAutoGenImage(CAutoGenImage *p);
	~CAutoGenImage(void);

protected:
	CString m_strField;
	CString m_strSrc;
	unsigned int m_nWidth;
	unsigned int m_nHeight;
	BOOL m_bOverwriteAll;
	BOOL m_bAskForMissingFiles;
	CString m_strFileTypeOut; // jpg, png, gif, ""=original

	CString m_strBrandingFile;
	unsigned int m_nBrandingTransparency;
	CUtilImage::Position m_BrandingPosition;

	CString m_strImageDirPrefix;
	CString m_strImageDirPostfix;
	CString m_strImageDir;

	COLORREF m_crFillUpColor;

public:
	BOOL getFillUpEnabled();
	COLORREF getFillUpColor();
	void setFillUpColor(COLORREF crRGB = -1); // -1 disable

	BOOL getAskForMissingFiles() { return m_bAskForMissingFiles; }
	void setAskForMissingFiles(BOOL bAsk) { m_bAskForMissingFiles = bAsk; }

	CString getField() { return m_strField; }
	void setField(CString field) { m_strField = field; }

	CString getSrc() { return m_strSrc; }
	void setSrc(CString src) { m_strSrc = src; }

	unsigned int getWidth() { return m_nWidth; }
	void setWidth(unsigned int width) { m_nWidth = width; }

	unsigned int getHeight() { return m_nHeight; }
	void setHeight(unsigned int height) { m_nHeight = height; }

	BOOL getOverwriteAll() { return m_bOverwriteAll; }
	void setOverwriteAll(BOOL bOverwriteAll) { m_bOverwriteAll = bOverwriteAll; }

	CString getBrandingFile() { return m_strBrandingFile; }
	void setBrandingFile(CString filename) { m_strBrandingFile = filename; }

	unsigned int getBrandingTransparency() { return m_nBrandingTransparency; }
	void setBrandingTransparency(unsigned int nPercent) { m_nBrandingTransparency = nPercent; }

	CUtilImage::Position getBrandingPosition() { return m_BrandingPosition; }
	void setBrandingPosition(CUtilImage::Position position) { m_BrandingPosition = position; }

	CString getImageDir() { return m_strImageDir; }
	void setImageDir(CString dir) { m_strImageDir = dir; }

	CString getImageDirPrefix() { return m_strImageDirPrefix; }
	void setImageDirPrefix(CString prefix) { m_strImageDirPrefix = prefix; }

	CString getImageDirPostfix() { return m_strImageDirPostfix; }
	void setImageDirPostfix(CString postfix) { m_strImageDirPostfix = postfix; }

	CString getFileTypeOut() { return m_strFileTypeOut; }
	void setFileTypeOut(CString filetype) { m_strFileTypeOut = filetype; }

	virtual void Serialize(CArchive& ar);

	// Vergleicht 2 CAutoGenImage-Obj. anhand ihrer Eigenschaften
	BOOL compareObjects(CAutoGenImage *pCompareWith);
};

class CItem;
class CIstoolDoc;
class CDBStatusDlg;

class CAutoGenImageUtil {
public:
	// Erzeugt ein Bild für genau einen Artikel und ein zugeh. CAutoGenImage-Obj.
	static CUtilImage::ScaleResult generateImage(CObject* pObj, BOOL bProcessVariants, CAutoGenImage* pScale, CIstoolDoc* pDoc, CStringList &statsout);
	// Erzeugt alle autom. generierten Bilder genau eines Artikels neu
	static int updateAutoGenImages(CItem *pItem, CIstoolDoc *pDoc);
	// Erzeugt alle autom. generierten Bilder genau einer Variante neu
	static int updateAutoGenImages(CSubItem *pSubItem, CIstoolDoc *pDoc);
	// Durchläuft alle Artikel und erzeugt die Bilder neu, deren Quellbild sich geändert hat
	static void synchronizeGeneratedFilesWithSrcs(CIstoolDoc* pdoc, CDBStatusDlg* pDlg);
	static CAutoGenImage* getAutoGenImageByName(CString name);
};
