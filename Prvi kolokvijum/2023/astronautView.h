
// astronautView.h : interface of the CastronautView class
//

#pragma once
#include "DImage.h"

class CastronautView : public CView
{
protected: // create from serialization only
	CastronautView() noexcept;
	DECLARE_DYNCREATE(CastronautView)

// Attributes
public:
	CastronautDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CastronautView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	float nadlakticaRot, podlakticaRot, sakaRot, ceoRobotRot, robotSX, robotSY, step;
	DImage* slike[9];
	void DrawBackground(CDC* pDC);
	void DrawImgTransparent(CDC* pDC, DImage* pImage);

	void Translate(CDC* pDC, float dX, float dY, bool rightMultiply);
	void Rotate(CDC* pDC, float angle, bool rightMultiply);
	void Scale(CDC* pDC, float sX, float sY, bool rightMultiply);

	void DrawHalf(CDC* pDC);
	void DrawFigure(CDC* pDC);
	void DrawHead(CDC* pDC);
// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
};

#ifndef _DEBUG  // debug version in astronautView.cpp
inline CastronautDoc* CastronautView::GetDocument() const
   { return reinterpret_cast<CastronautDoc*>(m_pDocument); }
#endif

