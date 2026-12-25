import processing.serial.*;

Serial myPort;
int iAngle = 90;
int prevAngle = 90;
int iDistance = 999;

int outerZone = 22;
int innerZone = 12;

// Live object width tracking
boolean trackingObject = false;
int startAngle = 0;
int lastDetectedAngle = 0;
float sumDistance = 0;
int hitCount = 0;
int missCount = 0;
String lastObjectSizeText = "Scanning 22 cm zone...";

void setup() {
  size(960, 560);
  frameRate(60);
  background(0);

  myPort = new Serial(this, "COM3", 115200);
  myPort.clear();
}

void draw() {
  fill(0, 16);
  noStroke();
  rect(0, 0, width, height - 85);

  if (myPort != null) {
    int packetsRead = 0;
    while (myPort.available() > 0 && packetsRead < 6) {
      String packet = myPort.readStringUntil('.');
      if (packet != null) {
        packetsRead++;
        packet = trim(packet.replace(".", ""));
        String[] parts = split(packet, ',');
        if (parts.length == 2) {
          int a = int(trim(parts[0]));
          int d = int(trim(parts[1]));
          if (a >= 30 && a <= 150) {
            prevAngle = iAngle;
            iAngle = a;
            iDistance = d;
            updateObjectWidthEstimate(iAngle, iDistance);
            drawSolidSweepSector();
          }
        }
      } else {
        break;
      }
    }
  }

  drawSonarGrid();
  drawStatusBar();
}

void drawSolidSweepSector() {
  pushMatrix();
  translate(width / 2, height - 85);
  float maxRadius = width * 0.43;

  float a1 = radians(min(prevAngle, iAngle) - 1.0);
  float a2 = radians(max(prevAngle, iAngle) + 1.0);

  noStroke();
  if (iDistance > 0 && iDistance <= outerZone) {
    float objRadius = map(iDistance, 0, outerZone, 0, maxRadius);
    fill(30, 240, 60, 140);
    triangle(0, 0, objRadius * cos(a1), -objRadius * sin(a1), objRadius * cos(a2), -objRadius * sin(a2));

    if (iDistance <= innerZone) {
      fill(255, 25, 25, 210);
    } else {
      fill(255, 120, 20, 190);
    }
    quad(
      objRadius * cos(a1), -objRadius * sin(a1),
      maxRadius * cos(a1), -maxRadius * sin(a1),
      maxRadius * cos(a2), -maxRadius * sin(a2),
      objRadius * cos(a2), -objRadius * sin(a2)
    );
  } else {
    fill(30, 240, 60, 150);
    triangle(0, 0, maxRadius * cos(a1), -maxRadius * sin(a1), maxRadius * cos(a2), -maxRadius * sin(a2));
  }
  popMatrix();
}

void updateObjectWidthEstimate(int angle, int dist) {
  if (dist > 0 && dist <= outerZone) {
    if (!trackingObject) {
      trackingObject = true;
      startAngle = angle;
      sumDistance = 0;
      hitCount = 0;
    }
    missCount = 0;
    lastDetectedAngle = angle;
    sumDistance += dist;
    hitCount++;

    if (hitCount >= 2) {
      float avgDist = sumDistance / hitCount;
      float angularSpanDeg = abs(lastDetectedAngle - startAngle) + 1;
      float estWidthCm = avgDist * radians(angularSpanDeg);

      String sizeLabel = "Small";
      if (estWidthCm >= 11.0) sizeLabel = "Large";
      else if (estWidthCm >= 4.5) sizeLabel = "Medium";

      lastObjectSizeText = "Width: ~" + nf(estWidthCm, 1, 1) + " cm (" + sizeLabel + ") @ " + nf(avgDist, 1, 0) + " cm";
    }
  } else if (trackingObject) {
    missCount++;
    if (missCount > 2) {
      trackingObject = false;
    }
  }
}

void drawSonarGrid() {
  pushMatrix();
  translate(width / 2, height - 85);
  noFill();
  float maxRadius = width * 0.43;

  float[] rings = {6, 12, 17, 22};
  for (float r : rings) {
    if (r == innerZone) {
      strokeWeight(2);
      stroke(255, 180, 0);
    } else {
      strokeWeight(1.5);
      stroke(98, 245, 31, 180);
    }
    float d = map(r, 0, outerZone, 0, maxRadius * 2);
    arc(0, 0, d, d, PI, TWO_PI);
  }

  strokeWeight(1);
  stroke(98, 245, 31, 120);
  for (int a = 30; a <= 150; a += 30) {
    float x = maxRadius * cos(radians(a));
    float y = -maxRadius * sin(radians(a));
    line(0, 0, x, y);
  }
  popMatrix();
}

void drawStatusBar() {
  fill(0);
  noStroke();
  rect(0, height - 85, width, 85);

  fill(98, 245, 31);
  textSize(19);
  text("Angle: " + iAngle + "°", 25, height - 48);

  if (iDistance <= innerZone) {
    fill(255, 50, 50);
    text("Dist: " + iDistance + " cm (CLOSE BLINK)", 180, height - 48);
  } else if (iDistance <= outerZone) {
    fill(255, 160, 40);
    text("Dist: " + iDistance + " cm (IN ZONE)", 180, height - 48);
  } else {
    fill(98, 245, 31);
    text("Dist: Clear (> 22 cm)", 180, height - 48);
  }

  fill(255, 225, 90);
  text(lastObjectSizeText, 480, height - 48);

  fill(160);
  textSize(13);
  text("Sweep: 30°–150° | Amber Ring: 12 cm (Progressive Blink) | Outer Ring: 22 cm (Solid Alert)", 25, height - 16);
}
