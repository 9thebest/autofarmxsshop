new 
	BananaTake[MAX_PLAYERS], 
    Autofarm_B[MAX_PLAYERS], 
    Autofarm_BT[MAX_PLAYERS], 
    Timer:AutoBTimer[MAX_PLAYERS],

    PlayerText:AutoFram_Nexter[MAX_PLAYERS][4];

enum BANANA_DATA
{
    BananaID,
    BananaModels,
    BananaTakeOn,
    Float: BananaPosX,
	Float: BananaPosY,
	Float: BananaPosZ,
    Float: BananaRotX,
	Float: BananaRotY,
	Float: BananaRotZ
};

Float:GetDistance2D(Float:x1, Float:y1, Float:x2, Float:y2) 
{
	return floatsqroot(
		((x1 - x2) * (x1 - x2)) +
		((y1 - y2) * (y1 - y2))
	);
}

Float:GetAbsoluteAngle(Float:angle) 
{
	while(angle < 0.0) {
		angle += 360.0;
	}
	while(angle > 360.0) {
		angle -= 360.0;
	}
	return angle;
}

Float:GetAngleToPoint(Float:fPointX, Float:fPointY, Float:fDestX, Float:fDestY) 
{
	return GetAbsoluteAngle(-(
		90.0 - (
			atan2(
				(fDestY - fPointY),
				(fDestX - fPointX)
			)
		)
	));
}

hook OnPlayerConnect(playerid) 
{
	BananaTake[playerid] = 0;
    Autofarm_B[playerid] = 0;
    Autofarm_BT[playerid] = 0;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if (BananaTake[playerid] == 1)
	{
		StopProgress(playerid);
	}
    if (Autofarm_BT[playerid] == 1)
    {
        Destroy_BAutoTextdraws(playerid);
    }
	return 1;
}

stock SetFacingPoint(playerid, Float:x, Float:y)
{
    new Float:pX, Float:pY, Float:pZ;
    GetPlayerPos(playerid, pX, pY, pZ);

    new Float:angle;

    if( y > pY ) angle = (-acos((x - pX) / floatsqroot((x - pX)*(x - pX) + (y - pY)*(y - pY))) - 90.0);
    else if( y < pY && x < pX ) angle = (acos((x - pX) / floatsqroot((x - pX)*(x - pX) + (y - pY)*(y - pY))) - 450.0);
    else if( y < pY ) angle = (acos((x - pX) / floatsqroot((x - pX)*(x - pX) + (y - pY)*(y - pY))) - 90.0);

    if(x > pX) angle = (floatabs(floatabs(angle) + 180.0));
    else angle = (floatabs(angle) - 180.0);

    return SetPlayerFacingAngle(playerid, angle);
}

stock GetXYFromAngle(&Float:x, &Float:y, Float:a, Float:distance) 
{
    x += (distance*floatsin(-a,degrees));
    y += (distance*floatcos(-a,degrees));
}
