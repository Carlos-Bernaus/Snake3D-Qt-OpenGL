#include "LL2GLWidget.h"

#include <vector>

#include <QTimer>

class MyGLWidget : public LL2GLWidget {
  Q_OBJECT

  public:
    MyGLWidget(QWidget *parent);
    ~MyGLWidget();

  protected:
  
    virtual void keyPressEvent (QKeyEvent *event);
    virtual void iniEscena();
    virtual void iniCamera();
    virtual void PipeTransform(glm::vec3 pos);
    virtual void paintGL();
    virtual void resizeGL(int w, int h);
    virtual void projectTransform();
    virtual void viewTransform();
    virtual void TerraTransform();
    virtual void mouseMoveEvent(QMouseEvent *e);
    virtual void mousePressEvent(QMouseEvent *e);
    virtual void SnakeHeadTransform();
    virtual void SnakeBodyTransform(glm::vec3 pos);
    virtual void SnakeTailTransform();
    virtual void MarbleTransform();

    // funció per comprovar si una nova posició de la serp és vàlida
    virtual bool checkPosition(glm::vec3 pos);

  public slots:
    void moureSerp();

  private:
  
    QTimer timer;
    bool timerActiu = false;
    int printOglError(const char file[], int line, const char func[]);
    int x_ant, y_ant;
    bool prespectiva = true;
    void calcularadi (glm::vec3 pmin, glm::vec3 pmax);
    float theta, psi, phi;
    float distancia;
    float ra;
    float radi;
    glm::vec3 centre;
   
};
