#include "ofApp.h"	

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openFrameworks");

	ofBackground(239);
	ofSetLineWidth(2);
}

//--------------------------------------------------------------
void ofApp::update() {

	ofSeedRandom(39);
}

//--------------------------------------------------------------
void ofApp::draw() {

	ofTranslate(ofGetWidth() * 0.5, ofGetHeight() * 0.5);

	ofColor face_color = ofColor(239);
	ofColor line_color = ofColor(39);

	for (int radius = 330; radius > 0; radius -= 10) {

		ofMesh face, line;
		line.setMode(ofPrimitiveMode::OF_PRIMITIVE_LINES);

		int start_deg = ofMap(ofNoise(radius * 0.03 + ofGetFrameNum() * 0.005), 0, 1, -360, 360);
		int deg_len = 30;

		face.addVertex(glm::vec3());
		face.addColor(face_color);
		line.addVertex(glm::vec3());
		line.addColor(line_color);
		for (int deg = start_deg; deg < start_deg + deg_len; deg++) {

			face.addVertex(glm::vec3() + glm::vec3(radius * cos(deg * DEG_TO_RAD), radius * sin(deg * DEG_TO_RAD), 0));
			face.addColor(face_color);

			line.addVertex(glm::vec3() + glm::vec3(radius * cos(deg * DEG_TO_RAD), radius * sin(deg * DEG_TO_RAD), 0));
			line.addColor(line_color);

			if (deg != start_deg) {

				face.addIndex(0);
				face.addIndex(face.getNumVertices() - 1);
				face.addIndex(face.getNumVertices() - 2);

				line.addIndex(line.getNumVertices() - 1);
				line.addIndex(line.getNumVertices() - 2);
			}
		}

		line.addIndex(0); line.addIndex(line.getNumVertices() - 1);
		line.addIndex(0); line.addIndex(1);

		face.draw();
		line.draw();
	}

	/*
	int start = 250;
	if (ofGetFrameNum() > start) {

		ostringstream os;
		os << setw(4) << setfill('0') << ofGetFrameNum() - start;
		ofImage image;
		image.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
		image.saveImage("image/cap/img_" + os.str() + ".jpg");
		if (ofGetFrameNum() - start >= 25 * 20) {

			std::exit(1);
		}
	}
	*/
}

//--------------------------------------------------------------
int main() {

	ofSetupOpenGL(720, 720, OF_WINDOW);
	ofRunApp(new ofApp());
}