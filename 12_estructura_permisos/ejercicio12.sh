#!/usr/bin/env bash
set -e

BASE="/tmp/proyecto_ej12"
rm -rf "$BASE"
mkdir -p "$BASE"/{obj,source,css,html,code,resource}

# 1. Crear grupos
for g in programacion desarrollo backend disenio config frontend codificacion configu; do
    groupadd -f "$g"
done

# 2. Crear usuarios (respetando mayusculas exactas del enunciado)
for u in jos123 kat3 vert4 lucck5 morX luck5 fros1 morx moxX; do
    id -u "$u" &>/dev/null || useradd -M -s /usr/sbin/nologin "$u"
done

# 3. Crear archivos vacios
touch "$BASE/obj/program1.ooo" "$BASE/obj/main.oo"
touch "$BASE/source/main.c" "$BASE/source/generate.c" "$BASE/source/loads.c"
touch "$BASE/css/style.css"
touch "$BASE/html/index.html" "$BASE/html/dashboard.html" "$BASE/html/login.html"
touch "$BASE/code/process.cpp" "$BASE/code/bsp.java" "$BASE/code/clear.py"
touch "$BASE/resource/image1.png" "$BASE/resource/image2.jpeg" "$BASE/resource/image3.gif"
touch "$BASE/config.rc"

# 4. Asignar propietarios, grupos y permisos exactos
chown jos123:programacion "$BASE/obj"                && chmod 777 "$BASE/obj"
chown jos123:desarrollo   "$BASE/obj/program1.ooo"   && chmod 775 "$BASE/obj/program1.ooo"
chown kat3:backend        "$BASE/obj/main.oo"        && chmod 764 "$BASE/obj/main.oo"

chown vert4:backend       "$BASE/source"             && chmod 744 "$BASE/source"
chown lucck5:backend      "$BASE/source/main.c"      && chmod 770 "$BASE/source/main.c"
chown vert4:backend       "$BASE/source/generate.c"  && chmod 755 "$BASE/source/generate.c" && setfacl -m g:config:r-x "$BASE/source/generate.c"
chown morX:programacion   "$BASE/source/loads.c"     && chmod 665 "$BASE/source/loads.c"

chown luck5:disenio       "$BASE/css"                && chmod 756 "$BASE/css"
chown jos123:disenio      "$BASE/css/style.css"      && chmod 534 "$BASE/css/style.css"

chown kat3:frontend       "$BASE/html"               && chmod 755 "$BASE/html"
chown kat3:frontend       "$BASE/html/index.html"    && chmod 666 "$BASE/html/index.html"
chown luck5:frontend      "$BASE/html/dashboard.html"&& chmod 764 "$BASE/html/dashboard.html"
chown vert4:frontend      "$BASE/html/login.html"    && chmod 655 "$BASE/html/login.html" && setfacl -m g:disenio:r-x "$BASE/html/login.html"

chown fros1:codificacion  "$BASE/code"               && chmod 556 "$BASE/code"
chown luck5:programacion  "$BASE/code/process.cpp"   && chmod 766 "$BASE/code/process.cpp"
chown jos123:programacion "$BASE/code/bsp.java"      && chmod 766 "$BASE/code/bsp.java"
chown fros1:programacion  "$BASE/code/clear.py"      && chmod 765 "$BASE/code/clear.py"

chown morx:disenio        "$BASE/resource"           && chmod 732 "$BASE/resource"
chown fros1:programacion  "$BASE/resource/image1.png"&& chmod 654 "$BASE/resource/image1.png" && setfacl -m g:configu:r-x "$BASE/resource/image1.png"
chown kat3:disenio        "$BASE/resource/image2.jpeg"&& chmod 467 "$BASE/resource/image2.jpeg"
chown moxX:disenio        "$BASE/resource/image3.gif"&& chmod 654 "$BASE/resource/image3.gif"

chown vert4:configu       "$BASE/config.rc"          && chmod 724 "$BASE/config.rc" && setfacl -m g:programacion:-w- "$BASE/config.rc"
