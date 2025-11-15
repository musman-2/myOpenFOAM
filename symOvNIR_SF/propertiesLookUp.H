/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2011 OpenFOAM Foundation
    Copyright (C) 2016 OpenCFD Ltd.
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

Global
    Read properties of fish

Description
    Added to symOvNIR_SF.C

\*---------------------------------------------------------------------------*/
//
//
vector comHead(propDict.lookup("comHead")); //read center of mass of head of fish
vector comTail(propDict.lookup("comTail")); //read center of mass of tail of fish
vector tailHinge(propDict.lookup("tailHinge")); //read the point where tail is hinged
scalar massHead(readScalar(propDict.lookup("massHead"))); //read mass of head
scalar massTail(readScalar(propDict.lookup("massTail"))); //read mass of tail
scalar phii(readScalar(propDict.lookup("phii"))); // read phase difference
scalar tailAmp(readScalar(propDict.lookup("tailAmp"))); // defined in radians ATAN(maxTailAmplitude/distance from hinge to end of tail)
scalar tailOmega(readScalar(propDict.lookup("tailOmega"))); //2 pi f defined in radians
tensor It(propDict.lookup("It")); //read moment of inertia of tail about its center of mass
tensor Ih(propDict.lookup("Ih")); //read moment of inertia of head about its center of mass
tensor iMatrix = tensor::I; // define identity matrix
scalar myOmegai(readScalar(initialDict.lookup("myOmega0")));
// read the components of points

scalar xcomTail = comTail[0];
//scalar ycomTail = comTail[1];

scalar xcomHead = comHead[0];
scalar ycomHead = comHead[1];

scalar xtailHinge = tailHinge[0];
scalar ytailHinge = tailHinge[1];

//Transform moment of inertia from center of mass to center of rotation

tensor Ih0 = Ih + (massHead * ((xcomHead* xcomHead) + (ycomHead * ycomHead)) * iMatrix); //moment of inertia of head about center of rotation //remains same throughout simulation
 Info << " Moment of Inertia of head is = " << Ih0 << endl;
//It0 = It + (massTail * ((xcomTail * xcomTail) + (ycomTail * ycomTail)) * iMatrix); //moment of inertia of head about center of rotation at time zero

/*
scalar xCOM(readScalar(propDict.lookup("xCOM")));
scalar yCOM(readScalar(propDict.lookup("yCOM")));
scalar xtailHinge(readScalar(propDict.lookup("xtailHinge")));
scalar ytailHinge(readScalar(propDict.lookup("ytailHinge")));
scalar tailAmp(readScalar(propDict.lookup("tailAmp")));
scalar tailOmega(readScalar(propDict.lookup("tailOmega")));
scalar phii(readScalar(propDict.lookup("phii")));
scalar massTail(readScalar(propDict.lookup("massTail")));
//scalar myOmega0(readScalar(initialDict.lookup("myOmega0")));
//scalar myOmega0 = 0;

tensor It(propDict.lookup("It"));
tensor Ih(propDict.lookup("Ih"));
tensor iMatrix = tensor::I; // (1,0,0,0,1,0,0,0,1);

*/
//
//*********************************************************************** //
