import * as THREE from "three";
import {useState,forwardRef,useImperativeHandle} from "react";
import { color } from "three/src/nodes/tsl/TSLCore.js";
import COLORS from "../data/colors"

function createSolvedCube()
{
    const stickers = [];
    const centreStickers = [];

    let index = 0;

    function addUpFace()
    {
        for(let row = 0; row < 3; row++)
        {
            for(let col = 0; col < 3; col++)
            {
                if(row == 1 && col == 1)
                {
                    centreStickers.push({
                        index: index++,

                        color: COLORS.U,

                        position: [
                            col - 1,
                            1.476,
                            row - 1
                        ],

                        rotation: [
                            Math.PI / 2,
                            0,
                            0
                        ]

                    })
                }
                else
                {
                    stickers.push({

                        index: index++,

                        color: "grey",

                        position: [
                            col - 1,
                            1.476,
                            row - 1
                        ],

                        rotation: [
                            Math.PI / 2,
                            0,
                            0
                        ]
                    });
                }
            }
        }
    }

    function addRightFace()
    {
        for(let row = 2; row >= 0; row--)
        {
            for(let col = 2; col >= 0; col--)
            {
                if(row == 1 && col == 1)
                {
                    centreStickers.push({
                        index: index++,

                        color: COLORS.R,

                        position: [
                            1.476,
                            row-1,
                            col-1
                        ],

                        rotation: [
                            0,
                            -Math.PI/2,
                            0
                        ]

                    })
                }
                else
                {
                    stickers.push({

                        index: index++,

                        color: "grey",

                        position: [
                            1.476,
                            row-1,
                            col-1
                        ],

                        rotation: [
                            0,
                            -Math.PI/2,
                            0
                        ]
                    });
                }
            }
        }
    }

    function addFrontFace()
    {
        for(let row = 2; row >= 0; row--)
        {
            for(let col = 0; col < 3; col++)
            {
                if(row == 1 && col == 1)
                {
                    centreStickers.push({
                        index: index++,

                        color: COLORS.F,

                        position: [
                            col - 1,
                            row - 1,
                            1.476
                        ],

                        rotation: [
                            0,
                            0,
                            Math.PI/2
                        ]

                    })
                }
                else
                {
                    stickers.push({

                        index: index++,

                        color: "grey",

                        position: [
                            col - 1,
                            row - 1,
                            1.476
                        ],

                        rotation: [
                            0,
                            0,
                            Math.PI/2
                        ]
                    });
                }
            }
        }
    }

    function addDownFace()
    {
        for(let row = 2; row >= 0; row--)
        {
            for(let col = 0; col < 3; col++)
            {
                if(row == 1 && col == 1)
                {
                    centreStickers.push({
                        index: index++,

                        color: COLORS.D,

                        position: [
                            col - 1,
                            -1.476,
                            row - 1
                        ],

                        rotation: [
                            -Math.PI / 2,
                            0,
                            0
                        ]

                    })
                }
                else
                {
                    stickers.push({

                        index: index++,

                        color: "grey",

                        position: [
                            col - 1,
                            -1.476,
                            row - 1
                        ],

                        rotation: [
                            -Math.PI / 2,
                            0,
                            0
                        ]
                    });
                }
            }
        }
    }

    function addLeftFace()
    {
        for(let row = 2; row >= 0; row--)
        {
            for(let col = 0; col < 3; col++)
            {
                if(row == 1 && col == 1)
                {
                    centreStickers.push({
                        index: index++,

                        color: COLORS.L,

                        position: [
                            -1.476,
                            row-1,
                            col-1
                        ],

                        rotation: [
                            0,
                            Math.PI/2,
                            0
                        ]

                    })
                }
                else
                {
                    stickers.push({

                        index: index++,

                        color: "grey",

                        position: [
                            -1.476,
                            row-1,
                            col-1
                        ],

                        rotation: [
                            0,
                            Math.PI/2,
                            0
                        ]
                    });
                }
            }
        }
    }

    function addBackFace()
    {
        for(let row = 0; row < 3; row++)
        {
            for(let col = 0; col < 3; col++)
            {
                if(row == 1 && col == 1)
                {
                    centreStickers.push({
                        index: index++,

                        color: COLORS.B,

                        position: [
                            col - 1,
                            row - 1,
                            -1.476
                        ],

                        rotation: [
                            0,
                            0,
                            Math.PI/2
                        ]

                    })
                }
                else
                {
                    stickers.push({

                        index: index++,

                        color: "grey",

                        position: [
                            col - 1,
                            row - 1,
                            -1.476
                        ],

                        rotation: [
                            0,
                            0,
                            Math.PI/2
                        ]
                    });
                }
            }
        }
    }

    addUpFace();
    addRightFace();
    addFrontFace();
    addDownFace();
    addLeftFace();
    addBackFace();
    return {stickers, centreStickers};
}

function createCubies()
{
    const cubies = [];
    for(let x = -1; x <= 1; x++)
    {
        for(let y = -1; y<=1; y++)
        {
            for(let z = -1; z <= 1; z++)
            {
                if(x == 0 && y == 0 && z == 0)  continue;
                cubies.push({position: [x,y,z]});
            }
        }
    }
    return cubies;
}

function Sticker({sticker, onClick}) {
  return (
    <mesh position={sticker.position} rotation={sticker.rotation} onClick = {(e) => {e.stopPropagation(); onClick(sticker.index);}}>
      <planeGeometry args={[0.82, 0.82]} />
      <meshStandardMaterial
        color={sticker.color}
        side={THREE.DoubleSide}
      />
    </mesh>
  );
}

function CentreSticker({centreSticker}){
    return(
        <mesh position = {centreSticker.position} rotation = {centreSticker.rotation}>
            <planeGeometry args = {[0.82, 0.82]}/>
            <meshStandardMaterial
                color={centreSticker.color}
                side={THREE.DoubleSide}
            />
        </mesh>
    )
}

function Cubie({position})
{
    return(
        <mesh position = {position}>
            <boxGeometry args = {[0.90,0.90,0.90]}/>
            <meshStandardMaterial color = "#111"/>
        </mesh>
    )
}

function color_to_int(color) 
{
    switch(color)
    {
        case COLORS.U:
            return 0;
        case COLORS.R:
            return 1;
        case COLORS.F:
            return 2;
        case COLORS.D:
            return 3;
        case COLORS.L:
            return 4;
        case COLORS.B:
            return 5;
        default:
            throw new Error("Invalid color");
    }
}

const Cube = forwardRef(function Cube({selectedColor},ref) {
    const initialCube = createSolvedCube();

    const [stickers, setStickers] = useState(initialCube.stickers);
    const centreStickers = initialCube.centreStickers;
    
    const cubies = createCubies();
    function handleStickerClick(index)
    {
        const newStickers = stickers.map(sticker =>
            sticker.index === index
                ? { ...sticker, color: selectedColor}
                : sticker
        );

        setStickers(newStickers);
    }

    function createState()
    {
        const state = new Array(54);
        for(const sticker of stickers)
        {
            state[sticker.index] = color_to_int(sticker.color);
        }
        for(const sticker of centreStickers)
        {
            state[sticker.index] = color_to_int(sticker.color);
        }
        return state;
    }

    useImperativeHandle(ref, () => ({
        createState
    }));

    return(
        <>
        {stickers.map(sticker => (<Sticker 
        key = {sticker.index}
        sticker = {sticker}
        onClick={handleStickerClick}/>))}
        {cubies.map(cubie => (<Cubie 
        position={cubie.position}/>))}
        {centreStickers.map(centreSticker => (<CentreSticker
        key ={centreSticker.index}
        centreSticker={centreSticker}/>))}
        </>
  );
})
export default Cube;