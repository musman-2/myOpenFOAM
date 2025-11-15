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
    fish speed

Description
    Calculates angular speed, angular acceleration and power consumption of fish.

\*---------------------------------------------------------------------------*/

// forceDict and powerDict is defined in createFields.H

functionObjects::forces f("forces", runTime, forceDict);

functionObjects::forces pow("forces", runTime, powerDict);

// calculate the forces
f.calcForcesMoments();
pow.calcForcesMoments();

// get the forces and moment

//vector F =  f.forceEff();

vector M = 2 * f.momentEff(); //moment of fish about center of tank
vector Mt = 2 * pow.momentEff(); // Moment of tail about hinge

// Info << " Force from solver = " << F << endl;
//Info << " Moment from solver = " << M << endl;
scalar dt = runTime.deltaT().value();

//updated center of mass of tail at each time step

scalar thetaa = tailAmp * Foam::sin((tailOmega * runTime.time().value()) + phii);

scalar thetaaDot = tailAmp * tailOmega* Foam::cos((tailOmega * runTime.time().value()) + phii);

scalar dist = Foam::mag(xcomTail - xtailHinge);

scalar xTail = xtailHinge - dist * Foam::cos(thetaa);

scalar yTail = ytailHinge - dist * Foam::sin(thetaa);

//scalar xTail = ((xcomTail - xtailHinge) * Foam::cos(thetaa)) - ((ycomTail - ytailHinge) * Foam::sin(thetaa))  + xtailHinge;

//scalar yTail = ((xcomTail - xtailHinge) * Foam::sin(thetaa)) + ((ycomTail - ytailHinge) * Foam::cos(thetaa)) + ytailHinge;

//
tensor It0 = It + (massTail * ((xTail * xTail) + (yTail*yTail)) * iMatrix); //Calculate moment of inertia of tail about center of rotation after each time step

Info << " Arm length  = " << dist << endl;
Info << " Center of mass of tail is  = " << vector(xTail,yTail,0) << endl;
Info << " Moment of inertia of tail is = " << It0 << endl;

tensor momInertia = Ih0 + It0; //moment of inertia of fish

vector alph = inv(momInertia) & vector(0,0,M[2]); //angular acceleration of fish caused by the z-xomponent of moment only

scalar myOmegaDot = alph[2]; //z-component of angular acceleration

dimensionedVector myVectorDot( "myVectorDot" , dimensionSet(0,0,-2,0,0,0,0), vector( 0 , 0 ,alph[2] ) ); //angular acceleration of fish considering all constraints

//scalar myOmegai = omegaZ.internalField()[0].component(vector::Z);

Info << " Angular velocity from previous timeStep is = " << myOmegai << endl;

scalar myOmega = myOmegai  + (alph[2] * dt); //calculate angular speed of fish 

dimensionedVector myVector( "myVector" , dimensionSet(0,0,-1,0,0,0,0), vector( 0 , 0 ,myOmega ) ); //angular velocity of fish considering all constraints

//Power calculation
scalar pow_t = Mt[2] * thetaaDot; //Power due to prescribed tail motion
scalar pow_f = M[2] * myOmega;
scalar pow_total = pow_t + pow_f;

Info << " Angular velocity is = " << myVector.value() << endl;
Info << " Angular Acceleration is = " << myVectorDot.value() << endl;
Info << " Power consumption is = " << pow_total << endl;

//*********************************************************************** //
