#pragma once
#include "afx.h"

#include "utilimage.h"

const CString AUTOSCALE_OUTDIR = "generatedimgs";

class CAutoScaleImage :
	public CObject
{
public:
	CAutoScaleImage();
	CAutoScaleImage(CAutoScaleImage *p);
	~CAutoScaleImage(void);

protected:
	CString m_strField;
	CString m_strSrc;
	unsigned int m_nWidth;
	unsigned int m_nHeight;
	BOOL m_bOverwriteAll;

	CString m_strBrandingFile;
	unsigned int m_nBrandingTransparency;
	CUtilImage::Position m_BrandingPosition;

	CString m_strImageDirPrefix;
	CString m_strImageDirPostfix;
	CString m_strImageDir;

public:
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

	virtual void Serialize(CArchive& ar);

	BOOL compareObjects(CAutoScaleImage *pCompareWith);
};

class CItem;
class CIstoolDoc;
class CDBStatusDlg;

class CAutoScaleImageUtil {
public:
	static CUtilImage::ScaleResult scaleImage(CItem* pItem, CAutoScaleImage* pScale, CIstoolDoc* pDoc, CStringList &statsout);
	static int updateAutoScaledImages(CItem *pItem, CIstoolDoc *pDoc);
	static void synchronizeScaledFilesWithSrcs(CIstoolDoc* pdoc);
};
