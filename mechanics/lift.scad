// mm. Export with openscad -D 'part="arm"' -o arm.stl lift.scad
part="preview"; // arm, bracket, saddle or preview
$fn=64;
hornPCD=18; bolt=3.4; hub=9; // buy a tapped four-hole metal disc
barStart=30; barLength=80; barSide=12.7;
pitch=10; inset=5; fixed=5.5; free=4.5;
depth=20; halfHeight=16;
bodyX=41; bodyY=21; earX=49.5; earY=10; earHole=4.5;
wall=5; faceW=78; faceH=70; centerY=40;
function endHole(i)=barStart+barLength-inset-i*pitch;
module drillY(x,y,z,d,h){
  translate([x,y,z]) rotate([-90,0,0]) cylinder(d=d,h=h);
}
module arm(){
  difference(){
    union(){
      translate([0,0,0]) cylinder(r=halfHeight,h=depth);
      translate([0,-halfHeight,0]) cube([barStart+inset*2+pitch,2*halfHeight,depth]);
    }
    translate([0,0,-1]) cylinder(d=hub,h=depth+2);
    for(a=[0:90:270])rotate([0,0,a]) translate([hornPCD/2,0,-1])
      cylinder(d=bolt,h=depth+2);
    for(i=[0,1])drillY(barStart+inset+i*pitch,-halfHeight-1,depth/2,fixed,2*halfHeight+2);
  }
}
module saddle(){
  difference(){
    cube([pitch+2*inset,6,32]);
    for(i=[0,1]) drillY(inset+i*pitch,-1,16,free,8);
  }
}
module bracket(){
  difference(){
    union(){
      cube([faceW,faceH,wall]);
      translate([0,0,-40]) cube([faceW,wall,40.1]);
    }
    translate([(faceW-bodyX)/2,centerY-bodyY/2,-1]) cube([bodyX,bodyY,wall+2]);
    for(i=[-1,1],j=[-1,1])
      translate([(faceW+i*earX)/2,centerY+j*earY/2,-1]) cylinder(d=earHole,h=wall+2);
    for(x=[10,faceW-10],z=[-10,-32])drillY(x,-1,z,5.5,wall+2);
  }
}
if(part=="arm") arm();
if(part=="bracket") rotate([-90,0,0]) bracket();
if(part=="saddle") rotate([90,0,0]) saddle();
if(part=="preview"){
  color("skyblue") arm();
  color("silver") translate([barStart,halfHeight,(depth-barSide)/2]) cube([barLength,barSide,barSide]);
  color("orange") translate([endHole(1)-inset,halfHeight+barSide,depth/2-16]) saddle();
  // Nominal axis 10 mm left of case center. Check the purchased servo.
  color("gray") translate([10-faceW/2,-centerY,-20]) bracket();
}
