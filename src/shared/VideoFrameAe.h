#pragma once
namespace vrv { namespace video { namespace frames {
inline const char* AeImportScript() {return R"VRVAE(// VRV frame capture import. File > Scripts > Run Script File in After Effects.
var VRV_FRAME_IMPORT = (function () {
    function fail(message) { throw Error("VRV capture: " + message); }
    function text(file) {
        file.encoding="UTF-8";
        if(!file.open("r"))fail("Cannot read " + file.fsName + ". " + file.error);
        var result;try{result=file.read();}finally{file.close();}return result;
    }
    // ExtendScript installations need not provide JSON.parse. Parse data,
    // never evaluate the capture manifest as a script.
    function json(source) {
        if(source.length>65536)fail("Manifest exceeds 64 KiB.");
        var at=0,depth=0;
        function white(){while(at<source.length&&/\s/.test(source.charAt(at)))++at;}
        function value(){
            white();if(++depth>16)fail("Manifest nesting is too deep.");
            var c=source.charAt(at),result,key,m;
            if(c=='"'){
                ++at;result="";
                while(at<source.length){
                    c=source.charAt(at++);if(c=='"'){--depth;return result;}
                    if(c=='\\'){
                        c=source.charAt(at++);
                        var escapes={'"':'"','\\':'\\','/':'/','b':'\b','f':'\f','n':'\n','r':'\r','t':'\t'};
                        if(c=='u'){var hex=source.substr(at,4);if(!/^[0-9a-fA-F]{4}$/.test(hex))fail("Invalid manifest Unicode escape.");result+=String.fromCharCode(parseInt(hex,16));at+=4;}
                        else if(escapes.hasOwnProperty(c))result+=escapes[c];else fail("Invalid manifest escape.");
                    }else{if(c.charCodeAt(0)<32)fail("Invalid manifest string.");result+=c;}
                }fail("Unterminated manifest string.");
            }
            if(c=='{'||c=='['){
                var object=c=='{',end=object?'}':']';result=object?{}:[];++at;white();
                if(source.charAt(at)==end){++at;--depth;return result;}
                while(true){
                    if(object){white();if(source.charAt(at)!='"')fail("Manifest object key is not a string.");key=value();
                        if(key=='__proto__'||key=='constructor'||key=='prototype'||result.hasOwnProperty(key))fail("Invalid or repeated manifest key.");
                        white();if(source.charAt(at++)!=':')fail("Manifest object has no colon.");result[key]=value();
                    }else result.push(value());
                    white();c=source.charAt(at++);if(c==end){--depth;return result;}if(c!=',')fail("Invalid manifest separator.");
                }
            }
            m=/^(true|false|null)/.exec(source.substr(at));if(m){at+=m[0].length;--depth;return m[0]=='null'?null:m[0]=='true';}
            m=/^-?(?:0|[1-9][0-9]*)(?:\.[0-9]+)?(?:[eE][+-]?[0-9]+)?/.exec(source.substr(at));
            if(!m)fail("Invalid manifest value.");at+=m[0].length;result=Number(m[0]);if(!isFinite(result))fail("Nonfinite manifest number.");--depth;return result;
        }
        var parsed=value();white();if(at!=source.length)fail("Unexpected text after manifest.");return parsed;
    }
    function integer(value,minimum,maximum,name){if(typeof value!="number"||value!=Math.floor(value)||value<minimum||value>maximum)fail("Invalid "+name+".");return value;}
    function contains(array,item){for(var i=0;i<array.length;++i)if(array[i]===item)return true;return false;}
    function number(value,name){if(value===""||!/^[-+]?(?:[0-9]+\.?[0-9]*|\.[0-9]+)(?:[eE][-+]?[0-9]+)?$/.test(value))fail("Invalid "+name+".");var n=Number(value);if(!isFinite(n))fail("Nonfinite "+name+".");return n;}
    function dot(a,b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}
    function world(p){return[p[0]*100,-p[1]*100,p[2]*100];}
    function cameraPose(values,width,height){
        var r=[values[4],values[5],values[6]],u=[values[8],values[9],values[10]],f=[values[12],values[13],values[14]],p=[values[16],values[17],values[18]];
        if(Math.abs(dot(r,r)-1)>.01||Math.abs(dot(u,u)-1)>.01||Math.abs(dot(f,f)-1)>.01||Math.abs(dot(r,u))>.01||Math.abs(dot(r,f))>.01||Math.abs(dot(u,f))>.01)fail("Camera basis is not orthonormal.");
        var yaw=Math.atan2(f[0],f[2]),pitch=Math.asin(Math.max(-1,Math.min(1,f[1])));
        var baseRight=[Math.cos(yaw),0,-Math.sin(yaw)],baseUp=[-Math.sin(yaw)*Math.sin(pitch),Math.cos(pitch),-Math.cos(yaw)*Math.sin(pitch)];
        var zoom=values[20]*width/2,vertical=values[25]*height/2;
        if(!(zoom>0)||Math.abs(zoom-vertical)>Math.max(.01,zoom*.001)||Math.abs(values[28])>.0001||Math.abs(values[29])>.0001)fail("Camera projection is asymmetric; the original matrices remain in camera.csv.");
        return{position:world(p),interest:world([p[0]+f[0]*10,p[1]+f[1]*10,p[2]+f[2]*10]),roll:-Math.atan2(dot(r,baseUp),dot(r,baseRight))*180/Math.PI,zoom:zoom};
    }
    function readCamera(file,manifest){
        var lines=text(file).replace(/\r/g,"").split("\n"),expected="frame,time_seconds,simulation_seconds,native_fov_radians",i;
        for(i=0;i<16;++i)expected+=",m"+i;for(i=0;i<16;++i)expected+=",p"+i;
        if(lines[0]!=expected)fail("Camera CSV header does not match this capture format.");
        var rows=[];for(i=1;i<lines.length;++i){if(i==lines.length-1&&lines[i]==="")break;
            var fields=lines[i].split(","),values=[];if(fields.length!=36)fail("Camera CSV row "+i+" is incomplete.");
            for(var j=0;j<fields.length;++j)values.push(number(fields[j],"camera CSV value"));
            if(values[0]!=rows.length||Math.abs(values[1]-rows.length*manifest.fps_denominator/manifest.fps_numerator)>0.000001)fail("Camera timestamps are not aligned with the image sequence.");
            rows.push(cameraPose(values,manifest.width,manifest.height));
        }
        if(rows.length!=manifest.frame_count)fail("Camera CSV length differs from the image sequence.");return rows;
    }
    function frameName(layer,index,extension){var digits=String(index);while(digits.length<8)digits="0"+digits;return layer+"_"+digits+"."+(extension||"png");}
    function extension(manifest,layer){return manifest.schema_version>=2&&manifest.layer_formats[layer]!=="png_bgra8"?"exr":"png";}
    function sequencePath(layer,kind){return layer+(kind?"/"+kind:"");}
    function sequenceName(layer,kind){return layer+(kind?"_"+kind:"");}
    function validateSequence(folder,layer,kind,count,ext,pathOverride,labelOverride){
        var path=folder.fsName+"/"+(pathOverride||sequencePath(layer,kind)),label=labelOverride||sequenceName(layer,kind);
        if(!new File(path+"/"+frameName(label,0,ext)).exists||!new File(path+"/"+frameName(label,count-1,ext)).exists)fail("Image sequence is incomplete: "+label+".");
        var files=new Folder(path).getFiles(label+"_*."+(ext||"png")),found={};
        for(var entry=0;entry<files.length;++entry)if(files[entry] instanceof File)found[files[entry].name]=true;
        for(var frame=0;frame<count;++frame)if(!found[frameName(label,frame,ext)])fail("Missing "+label+" frame "+frame+".");
    }
)VRVAE" R"VRVAE(    function orderedName(slot){var digits=String(slot);while(digits.length<8)digits="0"+digits;return "slot_"+digits;}
    function readOrdered(folder,manifest){
        var meta=manifest.ordered;if(!meta||meta.roles!=="ordered.csv"||meta.format!=="exr_rgba32f_linear")fail("Invalid ordered composition metadata.");
        var slots=integer(meta.slots,1,256,"ordered slots"),count=manifest.frame_count;if(slots*count>2000000)fail("Ordered composition exceeds its metadata budget.");
        var rows=text(new File(folder.fsName+"/ordered.csv"));if(rows.length>33554432)fail("Ordered roles exceed 32 MiB.");rows=rows.replace(/\r/g,"").split("\n");if(rows[0]!=="frame,slot,layer")fail("Invalid ordered role header.");
        var values=[],labels=["world","objects","effects","other"],previousFrame=-1,previousSlot=-1;
        for(var slot=0;slot<slots;++slot){values[slot]=[];for(var frame=0;frame<count;++frame)values[slot][frame]=0;var name=orderedName(slot);for(var kind=0;kind<3;++kind){var part=["color","emission","transmission"][kind];validateSequence(folder,name,part,count,"exr","ordered/"+name,name+"_"+part);}}
        for(var row=1;row<rows.length;++row){if(row==rows.length-1&&rows[row]==="")break;var fields=rows[row].split(",");if(fields.length!=3)fail("Invalid ordered role row.");var f=integer(number(fields[0],"ordered frame"),0,count-1,"ordered frame"),s=integer(number(fields[1],"ordered slot"),0,slots-1,"ordered slot"),role=0;
            for(var i=0;i<labels.length;++i)if(fields[2]===labels[i])role=i+1;if(!role||!contains(manifest.layers,fields[2])||f<previousFrame||(f==previousFrame&&s<=previousSlot))fail("Unknown, repeated or out-of-order semantic role.");values[s][f]=role;previousFrame=f;previousSlot=s;
        }return{slots:slots,roles:values};
    }
)VRVAE" R"VRVAE(    function importTake(folder,newProject){
        folder=folder instanceof Folder?folder:new Folder(folder);
        var manifest=json(text(new File(folder.fsName+"/capture.json")));
        if((manifest.schema_version!==1&&manifest.schema_version!==2&&manifest.schema_version!==3&&manifest.schema_version!==4)||manifest.complete!==true)fail("This recording is unfinished or uses an unsupported format.");
        if(manifest.first_frame!==0)fail("Unsupported first frame number.");
        integer(manifest.width,1,16384,"width");integer(manifest.height,1,16384,"height");integer(manifest.frame_count,1,100000000,"frame count");
        integer(manifest.fps_numerator,1,240000,"FPS numerator");integer(manifest.fps_denominator,1,10000,"FPS denominator");
        var fps=manifest.fps_numerator/manifest.fps_denominator;if(fps<1||fps>240)fail("FPS must be between 1 and 240.");
        var allowed=["composite","world","objects","effects","other","depth"],layers=manifest.layers;
        if(!(layers instanceof Array)||!layers.length||layers.length>6)fail("No valid image layers in manifest.");
        var hdr=manifest.schema_version>=2,colorHdr=manifest.schema_version==2||manifest.hdr_layers===true;
        var hasDepth=contains(layers,"depth");
        if((manifest.schema_version==3&&!hasDepth)||(hasDepth&&manifest.schema_version<3))fail("Depth requires schema 3 and its data metadata.");
        if(hasDepth){var d=manifest.depth;if(typeof manifest.hdr_layers!="boolean"||!d||typeof d!="object"||d instanceof Array||!contains(["device","camera","range"],d.encoding)||typeof d.near!="number"||typeof d.far!="number"||!isFinite(d.near)||!isFinite(d.far)||d.near<0||d.far<=d.near||typeof d.invert!="boolean"||(d.encoding=="camera"&&d.invert)||(typeof d.sample_selection!=="undefined"&&!contains(["first","minimum","maximum"],d.sample_selection))||d.axis!=="camera_z"||d.units!==(d.encoding=="camera"?"engine_distance":"normalized"))fail("Invalid Z-depth metadata.");}
        if(hdr){if(!manifest.layer_formats||typeof manifest.layer_formats!="object"||manifest.layer_formats instanceof Array||manifest.requires_linear_32bpc!==true||manifest.linear_working_space!=="sRGB IEC61966-2.1")fail("Unsupported HDR layer/color metadata.");
            for(var formatKey in manifest.layer_formats)if(manifest.layer_formats.hasOwnProperty(formatKey)&&(!contains(layers,formatKey)||!contains(allowed,formatKey)))fail("Unknown HDR layer format.");}
        var ordered=manifest.schema_version==4?readOrdered(folder,manifest):null;
        for(var i=0;i<layers.length;++i){if(!contains(allowed,layers[i]))fail("Unknown image layer.");for(var k=0;k<i;++k)if(layers[k]==layers[i])fail("Repeated image layer.");
            var expectedFormat="png_bgra8";if(layers[i]=="depth")expectedFormat="exr_rgba32f_data";else if(colorHdr&&layers[i]!="composite")expectedFormat="exr_rgba32f_linear";
            if(hdr&&manifest.layer_formats[layers[i]]!==expectedFormat)fail("Unsupported image format for "+layers[i]+": "+manifest.layer_formats[layers[i]]+" expected "+expectedFormat+".");
            if(!ordered||layers[i]=="composite"||layers[i]=="depth")validateSequence(folder,layers[i],"",manifest.frame_count,extension(manifest,layers[i]));
        }
        var cutouts=typeof manifest.cutout_layers=="undefined"?[]:manifest.cutout_layers;
        if(ordered&&cutouts.length)fail("Ordered slots already carry their mask helpers.");
        if(!(cutouts instanceof Array)||cutouts.length>3)fail("Invalid cutout helper layers.");
        for(i=0;i<cutouts.length;++i){if(!contains(["objects","effects","other"],cutouts[i])||!contains(layers,cutouts[i]))fail("Unknown cutout helper layer.");for(k=0;k<i;++k)if(cutouts[k]==cutouts[i])fail("Repeated cutout helper layer.");
            validateSequence(folder,cutouts[i],"emission",manifest.frame_count,extension(manifest,cutouts[i]));validateSequence(folder,cutouts[i],"transmission",manifest.frame_count,extension(manifest,cutouts[i]));}
        if(manifest.audio!==null&&manifest.audio!=="audio.wav")fail("Invalid audio filename.");
        if(manifest.camera!==null&&manifest.camera!=="camera.csv")fail("Invalid camera filename.");
        if(manifest.audio&&!new File(folder.fsName+"/audio.wav").exists)fail("Separate audio file is missing.");
        var cameraRows=manifest.camera?readCamera(new File(folder.fsName+"/camera.csv"),manifest):[];
        if(newProject){var project=app.project;if(!project||project.file||project.numItems)project=app.newProject();if(!project)return null;if(hdr){project.bitsPerChannel=32;project.workingSpace=manifest.linear_working_space;project.linearizeWorkingSpace=true;}}
        if(!app.project)fail("Open an After Effects project before importing.");
        if(hdr&&(app.project.bitsPerChannel!=32||app.project.workingSpace!=manifest.linear_working_space||!app.project.linearizeWorkingSpace))fail("HDR layers need a 32-bit linear sRGB project. Run open_new_after_effects_project.jsx to create one, or configure your current project before importing.");
)VRVAE" R"VRVAE(        var created=[],root=null,result=null;app.beginUndoGroup("Import VRV frame capture");
        try{
            root=app.project.items.addFolder(folder.name);created.push(root);
            var sources={};var addFileSequence=function(file,name){
                var options=new ImportOptions(file);
                options.sequence=manifest.frame_count>1;options.forceAlphabetical=false;
                var footage=app.project.importFile(options);created.push(footage);footage.parentFolder=root;
                if(!footage.mainSource.isStill)footage.mainSource.conformFrameRate=fps;
                if(footage.mainSource.hasAlpha)footage.mainSource.alphaMode=AlphaMode.STRAIGHT;
                footage.name=name;sources[footage.name]=footage;return footage;
            };
            var addSequence=function(base,kind){return addFileSequence(new File(folder.fsName+"/"+sequencePath(base,kind)+"/"+frameName(sequenceName(base,kind),0,extension(manifest,base))),base+(kind?"."+kind:""));};
            for(i=0;i<layers.length;++i)if(!ordered||layers[i]=="composite"||layers[i]=="depth")addSequence(layers[i],"");
            for(i=0;i<cutouts.length;++i){addSequence(cutouts[i],"emission");addSequence(cutouts[i],"transmission");}
            var duration=manifest.frame_count/fps,layerComp=app.project.items.addComp(folder.name+" - Layers",manifest.width,manifest.height,1,duration,fps);created.push(layerComp);layerComp.parentFolder=root;
            layerComp.comment="VRV frame capture; one world metre = 100 AE units. Camera CSV retains original matrices.";
            var addLayer=function(source,name,blend){var layer=layerComp.layers.add(source);layer.name=name;layer.outPoint=duration;if(typeof blend!="undefined")layer.blendingMode=blend;return layer;};
            var hasSeparated=false;if(!ordered)for(i=1;i<5;++i)if(sources[allowed[i]]){var base=allowed[i];
                if(sources[base+".transmission"])addLayer(sources[base+".transmission"],base+" - tint",BlendingMode.MULTIPLY);
                addLayer(sources[base],base);if(sources[base+".emission"])addLayer(sources[base+".emission"],base+" - glow",BlendingMode.ADD);hasSeparated=true;}
            if(ordered){
                var categories=["World","Objects","Effects","Other"],controls=[];
                for(var category=0;category<4;++category){var control=layerComp.layers.addShape();control.name=categories[category];control.guideLayer=true;control.transform.position.setValue([manifest.width/2,manifest.height/2]);control.comment="Controls every "+categories[category]+" pass: opacity, position, scale and rotation. Native order is preserved automatically.";controls.push(control);}
                for(var slot=0;slot<ordered.slots;++slot){var name=orderedName(slot),driver=layerComp.layers.addShape();driver.name="VRV "+name;driver.shy=true;driver.guideLayer=true;var selector=driver.property("ADBE Effect Parade").addProperty("ADBE Slider Control");selector.name="Category";var slider=selector.property(1),times=[],roles=[],previous=-1;
                    for(var frame=0;frame<manifest.frame_count;++frame){var role=ordered.roles[slot][frame];if(role!==previous){times.push(frame/fps);roles.push(role);previous=role;}}
                    slider.setValuesAtTimes(times,roles);for(var key=1;key<=slider.numKeys;++key)slider.setInterpolationTypeAtKey(key,KeyframeInterpolationType.HOLD,KeyframeInterpolationType.HOLD);
                    for(var category=0;category<4;++category){var reference=driver.property("ADBE Effect Parade").addProperty("ADBE Layer Control");reference.name="Control "+(category+1);reference.property(1).setValue(controls[category].index);}
                    for(var part=0;part<3;++part){var kind=["transmission","color","emission"][part],file=new File(folder.fsName+"/ordered/"+name+"/"+frameName(name+"_"+kind,0,"exr")),footage=addFileSequence(file,name+"."+kind),blend=BlendingMode.NORMAL;if(part==0)blend=BlendingMode.MULTIPLY;if(part==2)blend=BlendingMode.ADD;
                        var image=addLayer(footage,name+" - "+kind,blend);image.shy=true;
                        var select='var d=thisComp.layer("VRV '+name+'");var k=Math.round(d.effect("Category")(1));var c=k>0?d.effect("Control "+k)(1):null;';
                        image.transform.opacity.expression=select+'k>0?c.transform.opacity:0';
                        image.transform.position.expression=select+'k>0?c.transform.position:[thisComp.width/2,thisComp.height/2]';
                        image.transform.scale.expression=select+'k>0?c.transform.scale:[100,100]';
                        image.transform.rotation.expression=select+'k>0?c.transform.rotation:0';
                    }
                }
                layerComp.hideShyLayers=true;hasSeparated=true;
            }
            if(!hasSeparated&&sources.composite)layerComp.layers.add(sources.composite).outPoint=duration;
            var depthComp=null;if(sources.depth){depthComp=app.project.items.addComp(folder.name+" - Depth",manifest.width,manifest.height,1,duration,fps);created.push(depthComp);depthComp.parentFolder=root;depthComp.layers.add(sources.depth).outPoint=duration;depthComp.comment="Z-depth data: "+manifest.depth.encoding+"; "+manifest.depth.units+"; near="+manifest.depth.near+" far="+manifest.depth.far+" invert="+manifest.depth.invert+" samples="+(manifest.depth.sample_selection||"first")+". Keep this data separate from beauty/color effects.";}
            var compositeComp=null;if(sources.composite){compositeComp=app.project.items.addComp(folder.name+" - Composite",manifest.width,manifest.height,1,duration,fps);created.push(compositeComp);compositeComp.parentFolder=root;compositeComp.layers.add(sources.composite).outPoint=duration;}
            if(manifest.audio){var sound=app.project.importFile(new ImportOptions(new File(folder.fsName+"/audio.wav")));created.push(sound);sound.parentFolder=root;sound.name="audio";
                layerComp.layers.add(sound).outPoint=duration;if(compositeComp)compositeComp.layers.add(sound).outPoint=duration;
            }
            var camera=null;if(cameraRows.length){
                camera=layerComp.layers.addCamera("VRV Camera",[0,0]);camera.autoOrient=AutoOrientType.CAMERA_OR_POINT_OF_INTEREST;
                var transform=camera.property("ADBE Transform Group"),position=transform.property("ADBE Position"),interest=transform.property("ADBE Anchor Point"),roll=transform.property("ADBE Rotate Z"),zoom=camera.property("ADBE Camera Options Group").property("ADBE Camera Zoom");
                var times=[],positions=[],interests=[],rolls=[],zooms=[],previous=0;
                for(i=0;i<cameraRows.length;++i){var pose=cameraRows[i],angle=pose.roll;
                    if(i){while(angle-previous>180)angle-=360;while(angle-previous<-180)angle+=360;}previous=angle;
                    times.push(i/fps);positions.push(pose.position);interests.push(pose.interest);rolls.push(angle);zooms.push(pose.zoom);
                }
                position.setValuesAtTimes(times,positions);interest.setValuesAtTimes(times,interests);roll.setValuesAtTimes(times,rolls);zoom.setValuesAtTimes(times,zooms);
                var properties=[position,interest,roll,zoom];for(i=0;i<properties.length;++i)for(k=1;k<=properties[i].numKeys;++k){properties[i].setInterpolationTypeAtKey(k,KeyframeInterpolationType.LINEAR,KeyframeInterpolationType.LINEAR);if(i<2)properties[i].setSpatialAutoBezierAtKey(k,false);}
                camera.outPoint=duration;camera.comment="100 AE units per metre; native transform and projection in camera.csv.";
            }
            result={folder:root,layers:layerComp,composite:compositeComp,depth:depthComp,camera:camera,frameRate:fps,frameCount:manifest.frame_count};
        }catch(error){for(i=created.length-1;i>=0;--i)try{created[i].remove();}catch(removeError){}throw error;}
        finally{app.endUndoGroup();}return result;
    }
    return{parseManifest:json,cameraPose:cameraPose,importTake:importTake};
}());
if(typeof VRV_FRAME_IMPORT_NO_AUTO_RUN=="undefined"||!VRV_FRAME_IMPORT_NO_AUTO_RUN){
    try{var vrvImported=VRV_FRAME_IMPORT.importTake(new File($.fileName).parent);(vrvImported.composite||vrvImported.depth||vrvImported.layers).openInViewer();}
    catch(vrvImportError){alert(String(vrvImportError));}
}
)VRVAE";}
inline const char* AeNewProjectScript(){return R"VRVAE(// Open this capture in a new After Effects project.
var VRV_FRAME_OPEN_NEW = function(folder) {
    folder=folder instanceof Folder?folder:new Folder(folder);
    var previous=$.global.VRV_FRAME_IMPORT_NO_AUTO_RUN;
    $.global.VRV_FRAME_IMPORT_NO_AUTO_RUN=true;
    try{$.evalFile(new File(folder.fsName+"/import_after_effects.jsx"));return VRV_FRAME_IMPORT.importTake(folder,true);}
    finally{if(typeof previous=="undefined")delete $.global.VRV_FRAME_IMPORT_NO_AUTO_RUN;else $.global.VRV_FRAME_IMPORT_NO_AUTO_RUN=previous;}
};
if(typeof VRV_FRAME_IMPORT_NO_AUTO_RUN=="undefined"||!VRV_FRAME_IMPORT_NO_AUTO_RUN){
    try{var vrvNewProjectTake=VRV_FRAME_OPEN_NEW(new File($.fileName).parent);if(vrvNewProjectTake)(vrvNewProjectTake.composite||vrvNewProjectTake.depth||vrvNewProjectTake.layers).openInViewer();}
    catch(vrvNewProjectError){alert(String(vrvNewProjectError));}
}
)VRVAE";}
} } }
