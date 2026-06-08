/*
 * ============================================================
 *  SafeOrbit — Braço Rastreador de Antena (Antenna Tracker Arm)
 *  Modelagem 3D em OpenSCAD
 * ============================================================
 *
 * Peças modeladas:
 *   1. Base giratória (azimute) — acopla ao servo de azimute
 *   2. Elo intermediário (elevação) — acopla ao servo de elevação
 *   3. Suporte da antena (mount) — topo do braço
 *
 * Variáveis ajustáveis: altere os valores abaixo para
 * redimensionar todas as peças proporcionalmente.
 *
 * Servo 9g padrão: corpo 23×12×29 mm, eixo Ø4.8 mm
 * ============================================================
 */

// ── Variáveis globais (ajuste aqui) ──────────────────────
escala          = 1.0;   // fator de escala global (1.0 = tamanho real)
espessura_parede = 2.5 * escala;   // mm — espessura das paredes
folga_servo     = 0.4 * escala;   // mm — folga de encaixe do servo

// Dimensões do servo 9g (referência)
servo_comp  = 23 * escala;
servo_larg  = 12 * escala;
servo_alt   = 22 * escala;
servo_eixo  = 4.8 * escala;   // diâmetro do eixo

// Braço
brao_comp   = 60 * escala;   // comprimento do elo
brao_larg   = 18 * escala;   // largura do elo
brao_alt    = 12 * escala;   // altura/espessura do elo

// Base circular (azimute)
base_diam   = 55 * escala;
base_alt    = 8  * escala;

// Antena mount (topo)
mount_comp  = 45 * escala;
mount_larg  = 30 * escala;
mount_alt   = 6  * escala;

// ── Módulo: cavidade para servo 9g ───────────────────────
module cavidade_servo() {
    translate([0, 0, -0.1])
    cube([
        servo_comp + folga_servo,
        servo_larg + folga_servo,
        servo_alt  + folga_servo
    ], center = true);
    // furo do eixo
    translate([0, 0, servo_alt / 2])
    cylinder(h = espessura_parede + 2, d = servo_eixo + folga_servo, center = false, $fn = 32);
}

// ── Módulo: Base giratória (azimute) ─────────────────────
module base_azimute() {
    difference() {
        // corpo cilíndrico
        cylinder(h = base_alt, d = base_diam, center = false, $fn = 64);

        // cavidade central para o servo de azimute
        translate([0, 0, espessura_parede])
        cavidade_servo();

        // furo de passagem de cabo (lateral)
        translate([base_diam / 2 - espessura_parede - 3, 0, base_alt / 2])
        rotate([0, 90, 0])
        cylinder(h = base_diam, d = 4, center = true, $fn = 20);

        // rebaixo inferior (reduz peso)
        translate([0, 0, -0.1])
        cylinder(h = espessura_parede - 0.5, d = base_diam - 2 * espessura_parede * 3, $fn = 64);
    }
    // nervuras de reforço
    for (ang = [0, 90, 180, 270]) {
        rotate([0, 0, ang])
        translate([base_diam / 4, 0, 0])
        cube([base_diam / 2, espessura_parede, base_alt - espessura_parede], center = true);
    }
}

// ── Módulo: Elo intermediário (elevação) ─────────────────
module elo_elevacao() {
    difference() {
        // corpo do elo com bordas arredondadas (hull de cilindros)
        hull() {
            translate([ brao_comp / 2 - brao_larg / 2, 0, brao_alt / 2])
            cylinder(h = brao_alt, d = brao_larg, center = true, $fn = 32);
            translate([-brao_comp / 2 + brao_larg / 2, 0, brao_alt / 2])
            cylinder(h = brao_alt, d = brao_larg, center = true, $fn = 32);
        }

        // cavidade para servo de elevação (extremidade superior)
        translate([brao_comp / 2 - brao_larg / 2, 0, espessura_parede + servo_alt / 2])
        cavidade_servo();

        // furo do eixo no lado oposto (pino de articulação)
        translate([-brao_comp / 2 + brao_larg / 2, 0, brao_alt / 2])
        cylinder(h = brao_larg + 2, d = servo_eixo + folga_servo, center = true, $fn = 32);

        // canais de ventilação / redução de peso
        translate([0, 0, brao_alt / 2])
        cube([brao_comp * 0.35, brao_larg * 0.4, brao_alt + 2], center = true);
    }
}

// ── Módulo: Suporte de antena (mount) ────────────────────
module mount_antena() {
    difference() {
        // plataforma
        hull() {
            translate([ mount_comp / 2 - mount_alt / 2, 0, mount_alt / 2])
            cylinder(h = mount_alt, d = mount_alt, center = true, $fn = 32);
            translate([-mount_comp / 2 + mount_alt / 2, 0, mount_alt / 2])
            cylinder(h = mount_alt, d = mount_alt, center = true, $fn = 32);
        }

        // 4 furos de fixação da antena (M2.5)
        for (x = [-1, 1], y = [-1, 1]) {
            translate([x * (mount_comp / 2 - 8), y * (mount_larg / 2 - 6), -0.1])
            cylinder(h = mount_alt + 2, d = 2.7, $fn = 20);
        }

        // furo central pino de eixo de elevação
        translate([0, 0, mount_alt / 2])
        rotate([90, 0, 0])
        cylinder(h = mount_larg + 2, d = servo_eixo + folga_servo, center = true, $fn = 32);
    }

    // trilhos laterais (guia de antena)
    for (sy = [-1, 1]) {
        translate([0, sy * (mount_larg / 2 + espessura_parede / 2), mount_alt])
        cube([mount_comp * 0.8, espessura_parede, espessura_parede * 2], center = true);
    }
}

// ── Renderização (posicionadas lado a lado para impressão) ──
// Base azimute
translate([0, 0, 0])
color("SteelBlue")
base_azimute();

// Elo de elevação (deslocado para não sobrepor)
translate([0, base_diam * 0.75, 0])
color("DarkSlateGray")
elo_elevacao();

// Mount da antena
translate([0, base_diam * 1.5, 0])
color("CadetBlue")
mount_antena();
