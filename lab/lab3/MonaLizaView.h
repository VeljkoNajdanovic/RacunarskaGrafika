
// MonaLizaView.h : interface of the CMonaLizaView class
//

#pragma once
#include "DImage.h"


class CMonaLizaView : public CView
{
protected: // create from serialization only
	CMonaLizaView() noexcept;
	DECLARE_DYNCREATE(CMonaLizaView)


// Attributes
public:
	CMonaLizaDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

	//////////
	void Translate(CDC* pDC, float dX, float dY, bool rightMultiply);
	void Scale(CDC* pDC, float sX, float sY, bool rightMultiply);
	void Rotate(CDC* pDC, float angle, bool rightMultiply);
	void Mirror(CDC* pDC, bool mx, bool my, bool rightMultiply);
	void DrawGrid(CDC* memDC);
	void MakeItGray(DImage* img);
	void MakeItBlue(DImage* img);
	void MemDCTopDC(CDC* memDC, CDC* pDC);
	void MakeItRed(DImage* img); //ce treba za lab mzd
	void DrawTransparent(CDC* pDC, DImage* img, int x, int y);
	void SetPuzzle(CDC* pDC, CBitmap* bmp);
	// atributi
	DImage** part;
	const float C_PI = 3.141592653589793;
	const float stepAngle = C_PI / 180; // Jedan stepen
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

	

// Implementation
public:
	virtual ~CMonaLizaView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  // debug version in MonaLizaView.cpp
inline CMonaLizaDoc* CMonaLizaView::GetDocument() const
   { return reinterpret_cast<CMonaLizaDoc*>(m_pDocument); }
#endif

