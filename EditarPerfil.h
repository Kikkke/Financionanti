#include "FichaPersona.h"
#pragma once
#include "CampoNacimiento.h"
#include "Acceso.h"
#include "TareaAcceso.h"
#include "ConfirmarCorreo.h"
#include "Animaciones.h"
#include <QRegularExpressionValidator>
#include "CamposNombre.h"
#include "CampoContrasena.h"
#include <QDialog>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <functional>
#include <QScrollArea>
#include <QScreen>
inline bool editarPerfil(QWidget *padre,QString &nombre,QString &paterno,QString &materno,QString &correo,QDate &nacimiento,
                         const std::function<bool(const QString &,const QString &)> &autorizar, Sesion *sesion=nullptr) {
    DialogoGuardado d(padre);auto partes=armarDialogoPersona(d,"Editar mi cuenta",640,800);auto *l=partes.contenido;
    encabezadoPersona(l,avatarPersona(sesion?sesion->fotoRuta:QString(),56,nombre,paterno),"EDITANDO",nombreCompleto(nombre,paterno,materno),correo);
    auto *n=new QLineEdit(nombre);auto *ap=new QLineEdit(paterno);auto *am=new QLineEdit(materno);auto *c=new QLineEdit(correo);auto *fecha=crearCampoNacimiento();fecha->setDate(nacimiento);
    n->setObjectName("nombrePerfil");ap->setObjectName("paternoPerfil");am->setObjectName("maternoPerfil");c->setObjectName("correoPerfil");
    for(auto *campo:{n,ap,am}) {
        campo->setMaxLength(40);
        campo->setValidator(new QRegularExpressionValidator(QRegularExpression("[\\p{L}\\p{M} ]*"),campo));
    }
    c->setMaxLength(254);
    auto *actual=new QLineEdit;actual->setObjectName("claveActualPerfil");agregarVisibilidad(actual);
    actual->setPlaceholderText("Para cambiar el correo o la contraseña");
    auto *clave=new QLineEdit;auto *repetir=new QLineEdit;agregarVisibilidad(clave);agregarVisibilidad(repetir);
    // Dos secciones: datos personales y contraseña; "vacía la conserva" se indica una sola vez.
    auto *f=formularioSeccion(l,11,"Datos personales","Si cambias el correo, escribe abajo tu contraseña actual; te enviaremos un código al nuevo.");
    f->addRow("Nombre(s)",n);agregarApellidos(f,ap,am);f->addRow("Correo electrónico",c);f->addRow("Fecha de nacimiento",fecha);
    QVBoxLayout *cajaClave=nullptr;auto *claves=formularioSeccion(l,12,"Contraseña (opcional)","Escribe la actual para cambiar el correo o la contraseña.",&cajaClave);
    if(sesion) claves->addRow("Contraseña actual",actual);
    else actual->setParent(&d),actual->hide();
    claves->addRow("Nueva contraseña",clave);claves->addRow("Confirmar nueva contraseña",repetir);
    cajaClave->addWidget(textoPersona("8–15 caracteres, con mayúscula, minúscula, número y carácter especial; sin espacios.","caption"));l->addStretch();
    auto *error=mensajeDialogo(partes,"passwordHint");
    auto *acciones=partes.acciones;auto *cancelar=new QPushButton("Cancelar");auto *guardar=new QPushButton("Guardar cambios");guardar->setObjectName("primary");usarRol(guardar,"principal");guardar->setDefault(true);cancelar->setAutoDefault(false);acciones->addWidget(cancelar);acciones->addWidget(guardar);
    QObject::connect(cancelar,&QPushButton::clicked,&d,&QDialog::reject);
    QObject::connect(guardar,&QPushButton::clicked,&d,[&](){
        DatosRegistro datos{n->text(),ap->text(),am->text(),c->text(),clave->text(),repetir->text(),fecha->date()};
        QString fallo=Validaciones::perfil(datos);
        if(fallo.isEmpty() && (!datos.clave.isEmpty() || !datos.confirmacion.isEmpty())) {
            fallo=Validaciones::clave(datos.clave);
            if(fallo.isEmpty() && datos.clave!=datos.confirmacion) fallo="Las contraseñas no coinciden.";
        }
        if(!fallo.isEmpty()) {error->setText(fallo); return;}
        if(!autorizar(c->text().trimmed(),clave->text()))return;
        if(sesion) {
            const Sesion identidad=*sesion;
            const QString anterior=actual->text();
            confirmarCorreoNuevo(&d,error,identidad,identidad.usuarioId,identidad.correo,datos.correo,anterior,[&,identidad,datos,anterior](const CodigoCorreo &codigo){
                error->setText("Guardando cambios…");
                ejecutarAcceso(&d,[identidad,datos,anterior,codigo](ServicioAcceso &servicio){return servicio.actualizarPerfil(identidad,datos,anterior,codigo);},
                    [&](ResultadoAcceso r){
                        if(!r.correcto()){error->setText(r.error);return;}
                        *sesion=r.sesion;
                        nombre=sesion->nombre;paterno=sesion->paterno;materno=sesion->materno;
                        correo=sesion->correo;nacimiento=sesion->nacimiento;
                        d.accept();
                    });
            });
            return;
        }
        nombre=n->text().trimmed();paterno=ap->text().trimmed();materno=am->text().trimmed();correo=c->text().trimmed();nacimiento=fecha->date();d.accept();
    });
    ocupableAlPulsar(guardar);
    return d.exec()==QDialog::Accepted;
}
