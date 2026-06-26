#include "MyGLWidget.h"
#include <iostream>
#include <stdio.h>

#define printOpenGLError() printOglError(__FILE__, __LINE__)
#define CHECK() printOglError(__FILE__, __LINE__,__FUNCTION__)
#define DEBUG() std::cout << __FILE__ << " " << __LINE__ << " " << __FUNCTION__ << std::endl;

MyGLWidget::MyGLWidget(QWidget *parent=0) : LL2GLWidget(parent) 
{
  factorAngleX = 0.01f;
  factorAngleY = 0.01f;
  connect(&timer, SIGNAL(timeout()), this, SLOT(moureSerp()));
}

int MyGLWidget::printOglError(const char file[], int line, const char func[]) 
{
    GLenum glErr;
    int    retCode = 0;

    glErr = glGetError();
    const char * error = 0;
    switch (glErr)
    {
        case 0x0500:
            error = "GL_INVALID_ENUM";
            break;
        case 0x501:
            error = "GL_INVALID_VALUE";
            break;
        case 0x502: 
            error = "GL_INVALID_OPERATION";
            break;
        case 0x503:
            error = "GL_STACK_OVERFLOW";
            break;
        case 0x504:
            error = "GL_STACK_UNDERFLOW";
            break;
        case 0x505:
            error = "GL_OUT_OF_MEMORY";
            break;
        default:
            error = "unknown error!";
    }
    if (glErr != GL_NO_ERROR)
    {
        printf("glError in file %s @ line %d: %s function: %s\n",
                             file, line, error, func);
        retCode = 1;
    }
    return retCode;
}

MyGLWidget::~MyGLWidget()
{
}

bool MyGLWidget::checkPosition(glm::vec3 pos)
{
  if (pos.x < -13.0f || pos.x > 13.0f || pos.z < -13.0f || pos.z > 13.0f) return false;
  
  for (unsigned int i = 0; i < bodyPos.size(); i++)
  {
    if (glm::distance(pos, bodyPos[i]) < 0.1f) return false;
  }

  if (glm::distance(pos, tailPos) < 0.1f) return false;

  return true; 
}

void MyGLWidget::keyPressEvent(QKeyEvent* event) 
{
  makeCurrent();
  switch (event->key()) {
    case Qt::Key_Up: { 
      direction = glm::vec3(0, 0, -1); 
      if (!timerActiu) updateSnakeGame();      
      break;
    }
    case Qt::Key_Down: { 
      direction = glm::vec3(0, 0, 1);
      if(!timerActiu) updateSnakeGame();
      break;
        }
    case Qt::Key_Left: { 
      direction = glm::vec3(-1, 0, 0);
      if(!timerActiu) updateSnakeGame();
      break;
        }  
    case Qt::Key_Right: { 
      direction = glm::vec3(1, 0, 0);
      if(!timerActiu) updateSnakeGame();
      break;
        }
    case Qt::Key_C: { 
      prespectiva = !prespectiva;
      viewTransform();
      projectTransform(); 
      break;
        }           
    case Qt::Key_T: { 
      timerActiu = !timerActiu;
      if (timerActiu) timer.start(200);
      else timer.stop();
      break;
        }  
    case Qt::Key_R: { 
      iniEscena();
      iniCamera();
      break;
        }  
    default: event->ignore(); break;
  }
  update();
}

void MyGLWidget::iniEscena()
{
  glm::vec3 pmin(-15.0, 0.0, -15.0);
  glm::vec3 pmax(15.0, 3.0, 15.0);
  calcularadi(pmin, pmax);  
  radiEscena = radi;
  centreEscena = glm::vec3(0,0,0);

  headPos = glm::vec3(0, 0, 0);
  headAngle = 0; 
  
  bodyPos.clear();      
  bodyPos.push_back(glm::vec3(-1, 0, 0));     
  
  tailPos = glm::vec3(-2, 0, 0);
  tailAngle = 0;

  marblePos = glm::vec3(10, 0, 0);
  direction = glm::vec3(1,0,0);
  prespectiva = true;

  timer.stop();
  timerActiu = false;
  direction = glm::vec3(1,0,0);
  prespectiva = true;
}

void MyGLWidget::iniCamera()
{
  fov = float(M_PI) / 4.0f;
  distancia = radiEscena / sin(fov / 2.0f);
  theta = float(M_PI) / 4.0f;
  psi = 0.0f;

  viewTransform();
  projectTransform();
}

void MyGLWidget::calcularadi (glm::vec3 pmin, glm::vec3 pmax) {
   centre = (pmin+pmax)/2.0f;
   float dx = pmax.x - centre.x;
   float dy = pmax.y - centre.y;
   float dz = pmax.z - centre.z;
   radi = std::sqrt(dx*dx + dy*dy + dz*dz);
}

void MyGLWidget::paintGL ()
{
  glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Snakehead
  glBindVertexArray (VAO_models[SNAKE_HEAD]);
  SnakeHeadTransform();
  glDrawArrays(GL_TRIANGLES, 0, models[SNAKE_HEAD].faces().size()*3);


    // SnakeBody
  glBindVertexArray (VAO_models[SNAKE_BODY]);
  for (unsigned int i = 0; i < bodyPos.size(); i++)
  {  
	  SnakeBodyTransform(bodyPos[i]);
	  glDrawArrays(GL_TRIANGLES, 0, models[SNAKE_BODY].faces().size()*3);
  }


    // SnakeTail
  glBindVertexArray (VAO_models[SNAKE_TAIL]);
  SnakeTailTransform();
  glDrawArrays(GL_TRIANGLES, 0, models[SNAKE_TAIL].faces().size()*3);
  
  // Marble
  glBindVertexArray (VAO_models[MARBLE]);
  MarbleTransform();
  glDrawArrays(GL_TRIANGLES, 0, models[MARBLE].faces().size()*3);

  
  // Pipes
  glBindVertexArray (VAO_models[PIPE]);
  for (int i = 0; i < 30; i++) 
  {
    float coord = -14.5f + i; 
    PipeTransform(glm::vec3(coord, 0, -14.5f));
    glDrawArrays(GL_TRIANGLES, 0, models[PIPE].faces().size()*3);
    
    PipeTransform(glm::vec3(coord, 0, 14.5f));
    glDrawArrays(GL_TRIANGLES, 0, models[PIPE].faces().size()*3);

    PipeTransform(glm::vec3(-14.5f, 0, coord));
    glDrawArrays(GL_TRIANGLES, 0, models[PIPE].faces().size()*3);

    PipeTransform(glm::vec3(14.5f, 0, coord));
    glDrawArrays(GL_TRIANGLES, 0, models[PIPE].faces().size()*3);
  }

  //terra
  glBindVertexArray (VAO_Terra);
  TerraTransform();
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

  glBindVertexArray (0);
}


void MyGLWidget::resizeGL (int w, int h) 
{
#ifdef __APPLE__
  GLint vp[4];
  glGetIntegerv (GL_VIEWPORT, vp);
  ample = vp[2];
  alt = vp[3];
#else
  ample = w;
  alt = h;
#endif
  ra = float(ample) / float(alt);
  projectTransform();
}

void MyGLWidget::viewTransform () {
  glm::mat4 View(1.0f);

  if (prespectiva) {
    View = glm::translate(View, glm::vec3(0, 0, -distancia));
    View = glm::rotate(View, theta, glm::vec3(1, 0, 0));
    View = glm::rotate(View, -psi, glm::vec3(0, 1, 0));
    View = glm::translate(View, -centreEscena);
  } else {
    View = glm::translate(View, glm::vec3(0, 0, -distancia));
    View = glm::rotate(View, float(M_PI)/2.0f, glm::vec3(1, 0, 0)); 
    View = glm::translate(View, -centreEscena);
  }
  glUniformMatrix4fv (viewLoc, 1, GL_FALSE, &View[0][0]);
}

void MyGLWidget::projectTransform () {
  float zn = distancia - radiEscena;
  float zf = distancia + radiEscena;
  glm::mat4 Proj;

  if (prespectiva) {
      float fov_ajustado = fov;
      if (ra < 1.0f) fov_ajustado = 2.0f * atan(tan(fov / 2.0f) / ra);
      Proj = glm::perspective(fov_ajustado, ra, zn, zf);
  } else {
      float r = radiEscena; 
      float left, right, bottom, top;

      if (ra >= 1.0f) {
          left = -r * ra;
          right = r * ra;
          bottom = -r;
          top = r;
      } else {
          left = -r;
          right = r;
          bottom = -r / ra;
          top = r / ra;
      }
      Proj = glm::ortho(left, right, bottom, top, zn, zf);
  }
  glUniformMatrix4fv(projLoc, 1, GL_FALSE, &Proj[0][0]);
}


void MyGLWidget::PipeTransform (glm::vec3 pos) {
  glm::mat4 TG(1.0f);
  TG = glm::translate(TG, pos);
  float s = escalaModels[PIPE]; 
  TG = glm::scale(TG, glm::vec3(s, s * 3.0f, s));
  TG = glm::translate(TG, -centreBaseModels[PIPE]);
  glUniformMatrix4fv(transLoc, 1, GL_FALSE, &TG[0][0]);
}

void MyGLWidget::TerraTransform ()
{
  glm::mat4 TG(1.0f);
  TG = glm::scale(TG, glm::vec3(3.0f, 1.0f, 3.0f));
  glUniformMatrix4fv (transLoc, 1, GL_FALSE, &TG[0][0]);
}

void MyGLWidget::SnakeHeadTransform () {
  glm::mat4 TG(1.0f);
  TG = glm::translate(TG, headPos);
  float angleRad = glm::radians(headAngle);
  TG = glm::rotate(TG, angleRad - float(M_PI) / 2.0f, glm::vec3(0, 1, 0));
  TG = glm::scale(TG, glm::vec3(escalaModels[SNAKE_HEAD]));
  TG = glm::translate(TG, -centreBaseModels[SNAKE_HEAD]);
  glUniformMatrix4fv (transLoc, 1, GL_FALSE, &TG[0][0]);
}

void MyGLWidget::SnakeBodyTransform (glm::vec3 pos)
{
  glm::mat4 TG(1.0f);
  TG = glm::translate(TG, pos);
  TG = glm::scale(TG, glm::vec3(escalaModels[SNAKE_BODY]));
  TG = glm::translate(TG, -centreBaseModels[SNAKE_BODY]);
  glUniformMatrix4fv (transLoc, 1, GL_FALSE, &TG[0][0]);
}

void MyGLWidget::SnakeTailTransform ()
{
glm::mat4 TG(1.0f);
  TG = glm::translate(TG, tailPos);
  float angleRad = glm::radians(tailAngle);
  TG = glm::rotate(TG, angleRad, glm::vec3(0, 1, 0));
  TG = glm::scale(TG, glm::vec3(escalaModels[SNAKE_TAIL]));
  TG = glm::translate(TG, -centreBaseModels[SNAKE_TAIL]);
  glUniformMatrix4fv (transLoc, 1, GL_FALSE, &TG[0][0]);
}

void MyGLWidget::MarbleTransform ()
{
  glm::mat4 TG(1.0f);
  TG = glm::translate(TG, marblePos);
  TG = glm::scale(TG, glm::vec3(escalaModels[MARBLE] * 0.75f));
  TG = glm::translate(TG, -centreBaseModels[MARBLE]);
  glUniformMatrix4fv (transLoc, 1, GL_FALSE, &TG[0][0]);
}

void MyGLWidget::mousePressEvent(QMouseEvent *e) {
    x_ant = e->x();
    y_ant = e->y();
}

void MyGLWidget::mouseMoveEvent(QMouseEvent *e) {
    if (!prespectiva) return; 

    makeCurrent();
    if (e->buttons() == Qt::LeftButton && 
        !(e->modifiers() & (Qt::ShiftModifier | Qt::AltModifier | Qt::ControlModifier))) 
    {
        psi += (e->x() - x_ant) * factorAngleY;
        theta -= (e->y() - y_ant) * factorAngleX;

        viewTransform(); 
        update();        
    }
    x_ant = e->x();
    y_ant = e->y();
}

void MyGLWidget::moureSerp()
{
  makeCurrent();
  updateSnakeGame();
  update();
}