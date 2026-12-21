#ifndef RIBI_QTCANVASDIALOG_H
#define RIBI_QTCANVASDIALOG_H





#include <boost/checked_delete.hpp>
#include <boost/make_shared.hpp>
#include <boost/scoped_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/signals2.hpp>

#include "qthideandshowdialog.h"



namespace ribi {

struct QtCanvas;

///QtCanvasDialog makes QtCanvas displayable as a modal dialog
class QtCanvasDialog : public QtHideAndShowDialog
{
  Q_OBJECT

public:
  ///qtcanvas will be deleted when this object goes out of scope!
  QtCanvasDialog(QtCanvas * const qtcanvas);
  QtCanvasDialog(const QtCanvasDialog&) = delete;
  QtCanvasDialog& operator=(const QtCanvasDialog&) = delete;

  protected:
  void keyPressEvent(QKeyEvent *event) override;
  void keyReleaseEvent(QKeyEvent *event) override;
  void resizeEvent(QResizeEvent *) override;

  private:
  ~QtCanvasDialog() noexcept;
  friend void boost::checked_delete<>(QtCanvasDialog* x);
  friend void boost::checked_delete<>(const QtCanvasDialog* x);
  friend class boost::detail::sp_ms_deleter<QtCanvasDialog>;
  friend class boost::detail::sp_ms_deleter<const QtCanvasDialog>;

  QtCanvas * const m_qtcanvas;

  ///The connection to the QtCanvas its signal that it is destroyed,
  ///which must be disconnected when this dialog is destroyed
  boost::signals2::connection m_connection_on_destroy;

  void OnQtCanvasDestroy();
};

} //~namespace ribi

#endif // RIBI_QTCANVASDIALOG_H
