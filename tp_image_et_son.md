# TP synthèse de l'image et du son

> Romain CLEMENT  
> 18 oct. 2025

## Compilation du projet

Voir le [readme](README.md).

## Step 9

Pour cette étape, j'ai créé le mesh d'un cube où la normale de chaque vertex est alignée avec le centre du cube. L'étape de **rasterization** de la pipeline de rendu a interpolé les normales des vertices pour chaque fragment de chaque triangle, c'est ce procédé qui donne l'illusion que les normales sont arrangées en "sphère" autour du cube.

Ces normales sont ensuite utilisées par le **Fragment Shader** pour le calcul de la lumière. C'est ce qu'on voit dans l'image ci-dessous : la lumière diffuse projette un arc de cercle sur la face du cube qui est pourtant plate. Avec des normales qui sont paramétrées à la perpendiculaire de la face du cube, toute la face devrait être éclairée de manière égale par la lumière diffuse. On peut aussi le remarquer avec la lumière spéculaire : elle forme une tache de forme ovale, là où elle devrait être parfaitement ronde avec les normales "classiques".

![step09_screenshot](captures/step09_screenshot.png)

## Step 10

Pour cette étape, j'ai écrit une fonction qui crée le mesh du cylindre en fonction du nombre de faces de sa surface courbe et des diamètres de ses bases. Il a suffi de mettre un des deux diamètres à 0 pour créer un cône.

Aussi, j'ai ajouté un script au cylindre pour lui demander de tourner sur lui-même : [test/rotating_cylinder.h](test/rotating_cylinder.h) (voir vidéo ci-dessous).

<video src="captures/step10_video.mp4" controls preload></video>

## Step 11

J'ai utilisé la bibliothèque [assimp](https://github.com/assimp/assimp) (Asset Importer) pour importer le modèle `myster.obj`.

Aussi, j'ai écrit les fonctions du fichier [src/core/modelloader.cpp](src/core/modelloader.cpp) qui permettent de créer les instances de mes propres objets (`Mesh`, `Material`, etc.) à partir des données fournies par assimp.

![step11_screenshot](captures/step11_screenshot.png)
![step11_screenshot2](captures/step11_screenshot2.png)

## Step 12

Pour cette étape, j'ai créé une fonction qui me crée la "nappe" de triangles. Puis, à l'aide d'un script personnalisé, j'envoie au **Vertex Shader** le temps écoulé dans l'application (`glfwGetTime()`).

Dans le **Vertex Shader** ([res/shaders/SeaVertexShader.vert](res/shaders/SeaVertexShader.vert)), j'ai utilisé la formule des vagues de Gerstner trouvée sur Internet. Ce système ne modifie pas seulement la hauteur de chaque vertex, mais applique aussi un décalage horizontal pour rapprocher les points les uns des autres au sommet d'une vague, et les espacer au creux d'une vague.

<video src="captures/step12_video.mp4" controls preload></video>

## Bonus

J'ai réalisé différentes étapes du tutoriel **Learn OpenGL**, voilà ce que j'ai produit :

### Rendu des textures

<video src="captures/getting_started.mp4" controls preload></video>

### Système d'éclairage complet

Comprend :
- 2 lumières ponctuelles (une verte, l'autre magenta)
- 1 lumière directionnelle (blanche, qui vient du dessus, comme pour imiter le soleil)
- 1 lumière spot (placée et orientée comme la caméra, jaunâtre, fait office de lampe torche, on la remarque dans la vidéo ci-dessous à 0:33 secondes)

La vidéo met aussi en évidence l'utilisation d'une [specular map](res/textures/container2_specular.png), qui rend la bordure métallique plus réfléchissante que le bois.

<video src="captures/lighting.mp4" controls preload></video>

### Chargement d'un modèle complet

Chargement avec assimp, avec une texture, une normal map, une diffuse map et une specular map.

<video src="captures/model_loading.mp4" controls preload></video>
