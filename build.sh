rm -rf dist/linux

clear

cmake . -B dist/linux

cp -r assets dist/linux

cd dist/linux; make; cd ../..
cp -r ./assets ./dist/linux
