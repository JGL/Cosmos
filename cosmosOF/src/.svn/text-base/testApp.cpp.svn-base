#include "testApp.h"


// -----------------------------------------------------------------------------------------------------------------------------------------------------------
//
void testApp::setup()
{
	ofBackground(255,255,255);
	
	sender.setup( HOST, PORT );
	
	peteHellicarTune.loadSound("Cosmos1(bounceA).mp3");
	peteHellicarTune.setVolume(1.f);
	
	vidW = 640;
	vidH = 480;
	
	drawW = 320;
	drawH = 240;
	
	//lets try and load settings from xml
	//if it doesn't find settings it uses default values
	settings.loadFile("app-settings.xml");
	diffMode	= settings.getValue("THRESH_MODE", 0);
	threshold	= settings.getValue("THRESHOLD", 30);
	smoothPct   = settings.getValue("SMOOTH_PCT", 0.13f);
	tolerance   = settings.getValue("TOLERANCE", 20);
	
	//allocate our openCV images
	cvColor.allocate(vidW, vidH);
	cvGray.allocate(vidW, vidH);
	cvBackground.allocate(vidW, vidH);
	cvThresh.allocate(vidW, vidH);
	
	
	screenWidth  = ofGetWidth();
	screenHeight = ofGetHeight();	
	screenHToWRatio = screenHeight / screenWidth;
	
	cout << "screenHToWRatio: " << screenHToWRatio << endl;
	
	// this is a bit of a mess, fix later by maing the interface for the AVideoGrabber the same as the OF grabber
	
#ifdef USE_NANIKA_VIDEOCAPTURE
	
	int videoFrameRate = 60;
	//if( tmpSettings->settingExists("videoFrameRate") ) videoFrameRate = tmpSettings->getValueAsInt("videoFrameRate");
	
	int videoFormat = VID_FORMAT_Y8;
	//videoFormat = VID_FORMAT_YUV422; // color grabbing
	videoFormat = VID_FORMAT_Y8; // greyscale
	
#ifdef _USE_LIVE_VIDEO
	myGrabber.init( vidW, vidH, videoFormat, VID_FORMAT_BGR, videoFrameRate );
#else
	//vidPlayer.loadMovie("fingers.mov");
	vidPlayer.loadMovie("singlePerson-IR-640-480.mov");	
	vidPlayer.setLoopState(true);	
	vidPlayer.play();
#endif 
	
#else
#ifdef _USE_LIVE_VIDEO
	myGrabber.setVerbose(true);
	myGrabber.initGrabber(vidW,vidH);
#else
	//vidPlayer.loadMovie("fingers.mov");
	vidPlayer.loadMovie("singlePerson-IR-640-480.mov");	
	vidPlayer.setLoopState(true);	
	vidPlayer.play();
#endif 
#endif
	
	vidHToWRatio = (float)vidH / (float)vidW;
}

// -----------------------------------------------------------------------------------------------------------------------------------------------------------
//
void testApp::update()
{
    bool bNewFrame = false;
	
#ifdef USE_NANIKA_VIDEOCAPTURE
#ifdef _USE_LIVE_VIDEO
	myGrabber.update();
	bNewFrame = myGrabber.haveNewFrame();
#else
	vidPlayer.idleMovie();
	bNewFrame = vidPlayer.isFrameNew();
#endif	
#else	
#ifdef _USE_LIVE_VIDEO
	myGrabber.grabFrame();
	bNewFrame = myGrabber.isFrameNew();
#else
	vidPlayer.idleMovie();
	bNewFrame = vidPlayer.isFrameNew();
#endif
#endif // USE_NANIKA_VIDEOCAPTURE		
	
	if  (bNewFrame )
	{
		
		// again, this needs to move to a common interface..
#ifdef USE_NANIKA_VIDEOCAPTURE	
#ifdef _USE_LIVE_VIDEO
		memcpy( cvColor.getCvImage()->imageData, myGrabber.videoGrabber.finalImageDataPointer, vidW*vidH*3 );
		myGrabber.doneWithCurrentFrame(); // tell the grabber it can grab a new frame
#else
		cvColor.setFromPixels(vidPlayer.getPixels(), vidW,vidH);
#endif	
#else		
#ifdef _USE_LIVE_VIDEO
		cvColor.setFromPixels(myGrabber.getPixels(), vidW,vidH);
#else
		cvColor.setFromPixels(vidPlayer.getPixels(), vidW,vidH);
#endif
#endif // USE_NANIKA_VIDEOCAPTURE				
		
		cvGray = cvColor;
		
		//we want to get a background image when we first start
		if(ofGetFrameNum() < 3 ){
			cvBackground = cvGray;
		}
		
		//here we compare the current frame to the background
		//there are a couple of ways to do this
		//1. absolute difference, 2. lighter than, 3.darker than
		
		if(diffMode == 0){
			cvThresh = cvGray;
			cvThresh.absDiff(cvBackground);
		}else if(diffMode == 1){
			cvThresh = cvGray;
			cvThresh -= cvBackground;
		}else if(diffMode == 2){
			cvThresh = cvBackground;
			cvThresh -= cvGray;
		}
		
		cvThresh.threshold(threshold);
		int numBlobs = contour.findContours(cvThresh, 100, 9999999, 40, false, false);
		
		if(numBlobs > 0){			
			
			
			//lets store the bounding box and center point of our blob
			boundingBox = contour.blobs[0].boundingRect;
			centroid    = contour.blobs[0].centroid;
			
			//lets get out the contour data
			int length_of_contour = contour.blobs[0].pts.size();
			
			//clear the old contours
			contourReg.clear();
			contourReg.assign(length_of_contour, ofxPoint2f());
			contourSmooth.clear();
			contourSmooth.assign(length_of_contour, ofxPoint2f());
			
			//lets make a copy for ourselves
			for(int i = 0; i < length_of_contour; i++){
				contourReg[i] = contour.blobs[0].pts[i];
			}
			
			contourSimp.smooth(contourReg, contourSmooth, smoothPct);
			
			contourSimple.clear();
			contourSimp.simplify(contourSmooth, contourSimple, tolerance);
			contourSimp.convexHull(contourSimple, contourHull);
			
		}
		
	}	
}

// -----------------------------------------------------------------------------------------------------------------------------------------------------------
//
void testApp::draw()
{
	float widthScale = (float)drawW/vidW;
	float heightScale = (float)drawH/vidH;
	
	// original 
	ofSetColor(0x000000);
	ofDrawBitmapString("original image", 10, drawH + 15);
	ofSetColor(0xffffff);
	
	//color cv
	ofSetColor(0x000000);
	ofDrawBitmapString("color cv image", 10 + drawW, drawH + 15);
	ofSetColor(0xffffff);	
	cvColor.draw(drawW, 0, drawW, drawH);
	
	//gray cv
	ofSetColor(0x000000);
	ofDrawBitmapString("gray cv image", 10 + drawW * 2, drawH + 15);
	ofSetColor(0xffffff);	
	cvGray.draw(drawW * 2, 0, drawW, drawH);
	
	//cvBackground cv
	ofSetColor(0x000000);
	ofDrawBitmapString("background cv image", 10, 2 * drawH + 45);
	ofSetColor(0xffffff);	
	cvBackground.draw(0, drawH + 30, drawW, drawH);
	
	//cvThreshold cv
	ofSetColor(0x000000);
	string threshStr = "threshold cv image - thresh is ";
	threshStr += ofToString(threshold);
	threshStr +=  "\nthresh mode is: ";
	
	if(diffMode == 0)threshStr += "abs diff";
	if(diffMode == 1)threshStr += "lighter than";
	if(diffMode == 2)threshStr += "darker than";
	
	ofDrawBitmapString(threshStr, 10 + drawW, 2 * drawH + 45);
	ofSetColor(0xffffff);	
	cvThresh.draw(drawW, drawH + 30, drawW, drawH);
	contour.draw(drawW, drawH + 30, drawW, drawH);
	
	ofFill();
	ofSetColor(0x000000);
	ofRect(drawW*2, drawH + 30, drawW, drawH);
	contour.draw(drawW*2, drawH + 30, drawW, drawH);
	
	//lets draw the smoothed contour
	ofSetColor(0x000000);
	ofDrawBitmapString("smoothed contour - smoothPct: "+ofToString(smoothPct, 3), 10, 3 * drawH + 75);
	
	glPushMatrix();
	glTranslatef(0, 2 * drawH + 60, 0);
	ofFill();
	ofRect(0, 0, drawW, drawH);
	ofNoFill();
	ofSetColor(50, 0, 255);		
	ofBeginShape();
	for(int i = 0; i < contourSmooth.size(); i++){
		ofVertex(contourSmooth[i].x * widthScale, contourSmooth[i].y * heightScale);
	}
	ofEndShape(true);
	ofFill();
	glPopMatrix();
	
	//lets draw the simplified contour
	ofSetColor(0x000000);
	ofDrawBitmapString("simplified contour - tolerance: "+ofToString(tolerance, 3), drawW + 10, 3 * drawH + 90);
	
	glPushMatrix();
	glTranslatef(drawW, 2 * drawH + 60, 0);
	ofFill();
	ofRect(0, 0, drawW, drawH);
	ofNoFill();
	
	ofSetColor(50, 255, 0);		
	
	ofCircle(centroid.x*widthScale, centroid.y*heightScale, 5);
	ofBeginShape();
	for(int i = 0; i < contourSimple.size(); i++){
		ofVertex(contourSimple[i].x* widthScale, contourSimple[i].y * heightScale);
	}
	ofEndShape(true);
	ofFill();
	glPopMatrix();
	
	//lets draw the convex hull contour
	ofSetColor(0x000000);
	ofDrawBitmapString("convexHull of contour", 2*drawW + 10, 3 * drawH + 75);
	
	glPushMatrix();
	glTranslatef(2*drawW, 2 * drawH + 60, 0);
	ofFill();
	ofRect(0, 0, drawW, drawH);
	ofNoFill();
	
	ofSetColor(50, 255, 0);		
	
	ofCircle(centroid.x*widthScale, centroid.y*heightScale, 5);
	ofBeginShape();
	for(int i = 0; i < contourHull.size(); i++){
		ofVertex(contourHull[i].x*widthScale, contourHull[i].y*heightScale);
	}
	ofEndShape(true);
	for(int i = 0; i < contourHull.size(); i++){
		ofCircle(contourHull[i].x *widthScale, contourHull[i].y *heightScale, 2);
	}
	
	ofFill();
	glPopMatrix();
	
	
	//show key presses
	ofSetColor(0x000000);
	ofDrawBitmapString("'b' new background    UP/DOWN threshold    LEFT/RIGHT smooth   '-'/'=' simplfication   '1' '2' '3'  thresh mode    'c' camera settings", 10, ofGetHeight()-5);
	
	
	glColor3f(0.5f, 0.5f, 0.5f);
	sprintf(reportStr, "fps: %4.2f", ofGetFrameRate() );
	ofDrawBitmapString(reportStr, 10, screenHeight - 10);
}

//--------------------------------------------------------------
void testApp::keyPressed  (int key){ 
	
	if(key == 'b'){
		cvBackground = cvGray;
	}
	
	if(key == 'p'){
#ifdef _USE_LIVE_VIDEO
#else
		float speed = vidPlayer.getSpeed();
		
		if(speed == 0)vidPlayer.setSpeed(1.0);
		else vidPlayer.setSpeed(0.0);
#endif	
	}
	
	if(key =='1'){
		diffMode = 0;
	}else if(key =='2'){
		diffMode = 1;
	}else if(key == '3'){
		diffMode = 2;
	}
	
	if(key == OF_KEY_RIGHT){
		smoothPct += 0.01;
	}else if(key == OF_KEY_LEFT){
		smoothPct -= 0.01;
		if(smoothPct < 0)smoothPct = 0;
	}
	
	if(key == '='){
		tolerance += 2;
	}else if(key == '-'){
		tolerance -= 2;
		if(tolerance < 0)tolerance = 0;
	}
	
	if(key == OF_KEY_UP){
		threshold += 2;
	}else if(key == OF_KEY_DOWN){
		threshold -= 2;
		if(threshold < 0)threshold = 0;
	}
	
	
	if ( key =='q' || key == 'Q' )
	{
		ofxOscMessage m;
		m.setAddress( "/fadeInStars" );
		m.addIntArg( 1 );
		sender.sendMessage( m );
		//playing sound here
		peteHellicarTune.play();
	}
	if ( key =='a' || key == 'A' )
	{
		ofxOscMessage m;
		m.setAddress( "/startJourney" );
		m.addIntArg( 1 );
		sender.sendMessage( m );
	}
	if ( key =='z' || key == 'Z' )
	{
		ofxOscMessage m;
		m.setAddress( "/fadeToWhite" );
		m.addIntArg( 1 );
		sender.sendMessage( m );		
	}	
}

//--------------------------------------------------------------
void testApp::keyReleased  (int key){ 
	settings.setValue("THRESHOLD", threshold);
	settings.setValue("THRESH_MODE", diffMode);
	settings.setValue("SMOOTH_PCT", smoothPct);
	settings.setValue("TOLERANCE", tolerance);
	
	settings.saveFile("app-settings.xml");
}

//

// -----------------------------------------------------------------------------------------------------------------------------------------------------------
//
void testApp::mouseMoved(int x, int y )
{
	
}	

// -----------------------------------------------------------------------------------------------------------------------------------------------------------
//
void testApp::mouseDragged(int x, int y, int button)
{
	
}

// -----------------------------------------------------------------------------------------------------------------------------------------------------------
//
void testApp::mousePressed(int x, int y, int button)
{

}

// -----------------------------------------------------------------------------------------------------------------------------------------------------------
//
void testApp::mouseReleased()
{

}
