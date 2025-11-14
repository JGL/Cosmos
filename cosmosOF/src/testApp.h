#ifndef _TEST_APP
#define _TEST_APP

// Contains AVideoGrabber -Copyright 2007 Nanika. All rights reserved.
// Now included in ofxVideoGrabber, see http://openframeworks.cc for details on addons

#include "ofMain.h"

#define OF_ADDON_USING_OFXOPENCV
#define OF_ADDON_USING_OFXVECTORMATH
#define OF_ADDON_USING_OFXXMLSETTINGS
#define OF_ADDON_USING_OFXOSC

#define HOST "localhost"
#define PORT 4000

//#define USE_NANIKA_VIDEOCAPTURE
#define _USE_LIVE_VIDEO 

#include "ofAddons.h"
#include "contourSimplify.h"

#ifdef USE_NANIKA_VIDEOCAPTURE
#include "Video/AVideoGrabber.h"
#endif

class testApp : public ofSimpleApp
{
	
public:
	
	void setup();
	void update();
	void draw();
	
	void keyPressed  (int key);
	void keyReleased (int key);	
	void mouseMoved(int x, int y );
	void mouseDragged(int x, int y, int button);
	void mousePressed(int x, int y, int button);
	void mouseReleased();
	
private:
	
#ifdef USE_NANIKA_VIDEOCAPTURE
#ifdef _USE_LIVE_VIDEO
	AVideoGrabber 		myGrabber;
#else
	ofVideoPlayer 		vidPlayer;
#endif //_USE_LIVE_VIDEO	
#else
#ifdef _USE_LIVE_VIDEO
	ofVideoGrabber 		myGrabber;
#else
	ofVideoPlayer 		vidPlayer;
#endif //_USE_LIVE_VIDEO
#endif // USE_NANIKA_VIDEOCAPTURE	
	
	
	
	int vidW, vidH;
	int drawW, drawH;
	float videoToProcessScale;	
	float vidHToWRatio;
	
	float screenWidth;
	float screenHeight;
	float screenHToWRatio;
	
	bool showFPS;
	
	char reportStr[1024];
	
	ofxCvGrayscaleImage cvBackground;	
	ofxCvGrayscaleImage cvGray;
	ofxCvGrayscaleImage cvThresh;
	ofxCvColorImage cvColor;
	ofxCvContourFinder contour;
	
	contourSimplify contourSimp;
	
	ofxXmlSettings settings;
	
	vector <ofxPoint2f> contourReg;
	vector <ofxPoint2f> contourSmooth;
	vector <ofxPoint2f> contourSimple;
	vector <ofxPoint2f> contourHull;
	
	ofPoint centroid;
	ofRectangle boundingBox;
	
	float smoothPct;
	float tolerance;
	int threshold;
		int diffMode;	
	
		ofxOscSender sender;
	
		ofSoundPlayer  peteHellicarTune;
};

#endif
