#pragma once
#include "Apariencia.h"
#include <QPainter>

// Adorno de detrás de las pantallas, según el fondo elegido en «Apariencia». Es tenue a propósito.
void dibujarFondo(QPainter &p, const QSize &tamano, const Apariencia &apariencia);

// Sombra alrededor de una tarjeta. No se dibuja fuera de la zona indicada.
void dibujarSombra(QPainter &p, const QRect &tarjeta, const QRegion &zona, const Apariencia &apariencia);
